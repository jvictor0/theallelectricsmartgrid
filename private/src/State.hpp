#pragma once

#include <string>
#include <cstring>
#include <cassert>
#include <functional>
#include <type_traits>
#include "Json.hpp"
#include "SceneManager.hpp"

struct ParamEventLogger;
struct State;

void RecordStateChange(ParamEventLogger* paramEventLogger, State* state, int scene);

struct State
{
    static const size_t x_maxScenes = 8;
    static const size_t x_maxValueLen = 8;
    std::string m_name;
    size_t m_len;
    char* m_ptr;
    char m_buf[x_maxScenes * x_maxValueLen];
    char m_default[x_maxValueLen];
    int m_curScene;
    float m_boundary;
    int m_numScenes;
    ParamEventLogger* m_paramEventLogger;
    std::function<bool(const char*)> m_restoreValidator;

    State(std::string name, size_t len, char* ptr, int numScenes, ParamEventLogger* paramEventLogger)
        : m_name(name)
        , m_len(len)
        , m_ptr(ptr)
        , m_curScene(0)
        , m_numScenes(numScenes)
        , m_paramEventLogger(paramEventLogger)
    {
        memset(m_buf, 0, sizeof(m_buf));
        memset(m_default, 0, sizeof(m_default));
        assert(len <= x_maxValueLen);
        SetVal(m_default, m_ptr, m_len);
        SetVal(m_buf, m_ptr, m_len);
    }

    template<class T>
    T Get()
    {
        return *reinterpret_cast<T*>(m_ptr);
    }

    template<class T>
    void Set(T t)
    {
        SetVal(m_ptr, reinterpret_cast<char*>(&t), m_len);
        SetBytes(reinterpret_cast<char*>(&t), m_curScene);
    }

    template<class T>
    void SetRaw(T t)
    {
        SetVal(m_ptr, &t, m_len);
        SetVal(m_buf + m_curScene * m_len, &t, m_len);
    }

    void SetBytes(char* bytes, int scene)
    {
        SetVal(m_buf + scene * m_len, bytes, m_len);
        RecordStateChange(m_paramEventLogger, this, scene);
    }

    JSON ToJSON(JsonArena& a)
    {
        SaveValToScene();
        JSON ret = a.Array();
        for (int s = 0; s < m_numScenes; ++s)
        {
            for (size_t i = 0; i < m_len; ++i)
            {
                ret.Append(a.Integer(m_buf[s * m_len + i]));
            }
        }

        return ret;
    }

    void SetFromJSON(JSON jin)
    {
        size_t len = jin.Size();
        for (int s = 0; s < m_numScenes; ++s)
        {
            const size_t start = s * m_len;
            if (len < start + m_len)
            {
                break;
            }

            char bytes[x_maxValueLen];
            bool valid = true;
            for (size_t i = 0; i < m_len; ++i)
            {
                const JSON byte = jin.GetAt(start + i);
                if (!byte.m_node || byte.m_node->m_type != JsonType::Integer
                    || byte.m_node->m_int < -128 || byte.m_node->m_int > 255)
                {
                    valid = false;
                    break;
                }

                bytes[i] = static_cast<char>(byte.m_node->m_int);
            }

            valid = valid && (!m_restoreValidator || m_restoreValidator(bytes));
            std::memcpy(m_buf + start, valid ? bytes : m_default, m_len);
        }

        SetVal(m_ptr, m_buf + m_curScene * m_len, m_len);
    }

    template<class T, class Predicate>
    State* ValidateRestore(Predicate valid)
    {
        static_assert(std::is_integral_v<T> || std::is_enum_v<T>);
        assert(m_len == sizeof(T));
        m_restoreValidator = [valid](const char* bytes)
        {
            if constexpr (std::is_same_v<T, bool>)
            {
                static_assert(sizeof(bool) == 1);
                return (bytes[0] == 0 || bytes[0] == 1) && valid(bytes[0] == 1);
            }
            else
            {
                T value;
                std::memcpy(&value, bytes, sizeof(T));
                return valid(value);
            }
        };
        return this;
    }

    template<class T>
    State* RestoreRange(T lower, T upper)
    {
        return ValidateRestore<T>([lower, upper](T value) { return lower <= value && value <= upper; });
    }

    void SaveValToScene()
    {
        SetVal(m_buf + m_curScene * m_len, m_ptr, m_len);
    }

    void SetVal(void* dst, void* src, size_t len)
    {
        switch (len)
        {
            case 1:
            {
                *reinterpret_cast<uint8_t*>(dst) = *reinterpret_cast<uint8_t*>(src);
                break;
            }
            case 2:
            {
                *reinterpret_cast<uint16_t*>(dst) = *reinterpret_cast<uint16_t*>(src);
                break;
            }
            case 4:
            {
                *reinterpret_cast<uint32_t*>(dst) = *reinterpret_cast<uint32_t*>(src);
                break;
            }
            case 8:
            {
                *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(src);
                break;
            }
            default:
            {
                assert(false);
                break;
            }
        }
    }

    void LoadValFromScene(int scene)
    {
        if (scene == m_curScene)
        {
            return;
        }

        SetVal(m_ptr, m_buf + scene * m_len, m_len);
        m_curScene = scene;
    }

    void CopyToScene(int scene)
    {
        SetBytes(m_ptr, scene);
    }

    void RevertToDefaultForScene(int scene)
    {
        SetBytes(m_default, scene);
        if (scene == m_curScene)
        {
            SetVal(m_ptr, m_default, m_len);
        }
    }

    void HandleSceneInfoChange(SmartGrid::SceneManager* sceneManager)
    {
        if (sceneManager->m_blendFactor < m_boundary)
        {
            LoadValFromScene(sceneManager->m_scene1);
        }
        else
        {
            LoadValFromScene(sceneManager->m_scene2);
        }
    }
};
