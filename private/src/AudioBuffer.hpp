#pragma once

#include "BufferResampler.hpp"
#include "SampleTimer.hpp"
#include "WavReader.hpp"

#include <cctype>
#include <cmath>
#include <cstring>
#include <dirent.h>
#include <memory>
#include <string>
#include <sys/stat.h>
#include <unordered_map>
#include <vector>

struct AudioBuffer
{
    std::vector<float> m_buffer;
    std::string m_fileName;

    // Loads a WAV file; stereo (or more) sums channels 0 and 1 into mono floats.
    // Unsupported format leaves the buffer empty.
    //
    void LoadFromFile(const char* fileName)
    {
        m_buffer.clear();

        WavReader wavReader;
        if (!wavReader.LoadFromFile(fileName))
        {
            return;
        }

        wavReader.WriteLeftRightSum(m_buffer);

        const double fileRate = static_cast<double>(wavReader.m_sampleRate);
        const double hostRate = static_cast<double>(SampleTimer::x_hostSampleRate);
        if (0.0 < fileRate)
        {
            const double rel = std::abs(fileRate - hostRate) / hostRate;
            if (BufferResampler::x_rateMatchEpsilon <= rel)
            {
                const size_t inFrames = m_buffer.size();
                const size_t outFrames = BufferResampler::OutputFrameCount(inFrames, fileRate, hostRate);
                if (inFrames == 0 || outFrames == 0)
                {
                    return;
                }

                std::unique_ptr<float[]> inHold(new float[inFrames]);
                std::memcpy(inHold.get(), m_buffer.data(), inFrames * sizeof(float));

                m_buffer.resize(outFrames);

                size_t written = 0;
                if (!BufferResampler::ResampleToRate(
                        inHold.get(),
                        inFrames,
                        fileRate,
                        hostRate,
                        m_buffer.data(),
                        outFrames,
                        &written))
                {
                    m_buffer.clear();
                    return;
                }

                if (written != outFrames)
                {
                    m_buffer.resize(written);
                }
            }
        }
    }
};

struct AudioBufferBank
{
    std::vector<std::shared_ptr<AudioBuffer>> m_audioBuffers;
    std::string m_directoryName;

    void LoadFromDirectory(const char* absoluteDirectoryPath, const char* relativeDirectoryPath, std::unordered_map<std::string, std::shared_ptr<AudioBuffer>>* existingByFileName)
    {
        m_audioBuffers.clear();
        m_directoryName = relativeDirectoryPath ? relativeDirectoryPath : "";

        DIR* directory = opendir(absoluteDirectoryPath);
        if (!directory)
        {
            return;
        }

        struct dirent* entry = readdir(directory);
        while (entry)
        {
            const char* baseName = entry->d_name;
            std::string absoluteFileName = GetFileName(absoluteDirectoryPath, baseName);
            if (IsWavFile(absoluteFileName.c_str()) && IsRegularFile(absoluteFileName.c_str()))
            {
                bool reused = false;

                if (existingByFileName)
                {
                    auto reuseIt = existingByFileName->find(baseName);
                    if (reuseIt != existingByFileName->end())
                    {
                        m_audioBuffers.push_back(reuseIt->second);
                        existingByFileName->erase(reuseIt);
                        reused = true;
                    }
                }

                if (!reused)
                {
                    std::shared_ptr<AudioBuffer> buf = std::make_shared<AudioBuffer>();
                    buf->m_fileName = baseName;
                    buf->LoadFromFile(absoluteFileName.c_str());
                    m_audioBuffers.push_back(buf);
                }
            }

            entry = readdir(directory);
        }

        closedir(directory);
    }

    AudioBufferBank* ReloadFromDirectory(const char* absoluteDirectoryPath, const char* relativeDirectoryPath)
    {
        std::unordered_map<std::string, std::shared_ptr<AudioBuffer>> existingByFileName;
        for (const std::shared_ptr<AudioBuffer>& buf : m_audioBuffers)
        {
            existingByFileName[buf->m_fileName] = buf;
        }

        AudioBufferBank* bank = new AudioBufferBank();
        bank->LoadFromDirectory(absoluteDirectoryPath, relativeDirectoryPath, &existingByFileName);
        return bank;
    }

    std::string GetFileName(const char* directoryName, const char* fileName) const
    {
        std::string result = directoryName;
        if (!result.empty() && result[result.size() - 1] != '/')
        {
            result += "/";
        }

        result += fileName;
        return result;
    }

    bool IsWavFile(const char* fileName) const
    {
        std::string name = fileName;
        if (name.size() < 4)
        {
            return false;
        }

        size_t extensionOffset = name.size() - 4;
        return std::tolower(static_cast<unsigned char>(name[extensionOffset + 0])) == '.'
            && std::tolower(static_cast<unsigned char>(name[extensionOffset + 1])) == 'w'
            && std::tolower(static_cast<unsigned char>(name[extensionOffset + 2])) == 'a'
            && std::tolower(static_cast<unsigned char>(name[extensionOffset + 3])) == 'v';
    }

    bool IsRegularFile(const char* fileName) const
    {
        struct stat fileStatus;
        if (stat(fileName, &fileStatus) != 0)
        {
            return false;
        }

        return S_ISREG(fileStatus.st_mode);
    }
};
