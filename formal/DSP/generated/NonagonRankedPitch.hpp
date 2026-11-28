#pragma once

// Generated from Nonagon.Runtime.rankedPitch. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct NonagonRankedPitch
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            std::array<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, size_t, double>>, 64> m_entries;
            struct m_chooser_Element
            {
                unsigned char m_lens;
                unsigned m_baseStrategy;
                unsigned m_strategy;
            };

            std::array<m_chooser_Element, 9> m_chooser;
            std::array<size_t, 64> m_pitchOrder;
        } m_harmonic;

        unsigned char m_lens;
        unsigned char m_slice;
        size_t m_rank;
    };

    template<typename Input>
    static double Evaluate([[maybe_unused]] const Input& input)
    {
        const unsigned char v0 = (input.m_lens & input.m_slice);
        [[maybe_unused]] unsigned char loop_v1;
        loop_v1 = static_cast<unsigned char>(1ULL);
        for (std::size_t v2 = 0; v2 < 6; ++v2)
        {
            const bool v3 = (((static_cast<unsigned long long>(input.m_lens) >> v2) & 1u) != 0);
            const bool v4 = (v3 == true);
            unsigned char v6;
            if (v4)
            {
                v6 = loop_v1;
            }
            else
            {
                const unsigned char v5 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v1) << 1 : 0ULL) & 127ULL);
                v6 = v5;
            }

            loop_v1 = v6;
        }

        const size_t v7 = static_cast<size_t>(loop_v1);
        const size_t v8 = (v7 < 1 ? 0 : v7 - 1);
        const bool v9 = (input.m_rank <= v8);
        size_t v11;
        if (v9)
        {
            v11 = input.m_rank;
        }
        else
        {
            const size_t v10 = (v7 < 1 ? 0 : v7 - 1);
            v11 = v10;
        }

        const size_t v12 = static_cast<size_t>(v0);
        struct loop_v13_Type
        {
            unsigned char m_fst;
            struct
            {
                size_t m_fst;
                size_t m_snd;
            } m_snd;

        };

        [[maybe_unused]] loop_v13_Type loop_v13;
        loop_v13.m_fst = static_cast<unsigned char>(0ULL);
        loop_v13.m_snd.m_fst = v11;
        loop_v13.m_snd.m_snd = v12;
        for (std::size_t v14 = 0; v14 < 64; ++v14)
        {
            const size_t v15 = static_cast<size_t>(loop_v13.m_fst);
            const unsigned char v16 = static_cast<unsigned char>(input.m_harmonic.m_pitchOrder[v15]);
            const unsigned char v17 = (input.m_lens & v16);
            const size_t v18 = static_cast<size_t>(v17);
            const size_t v19 = static_cast<size_t>(v0);
            const bool v20 = (v18 == v19);
            bool v21;
            if (v20)
            {
                v21 = true;
            }
            else
            {
                v21 = false;
            }

            const bool v22 = (v21 == true);
            bool v37;
            unsigned char v38;
            size_t v39;
            size_t v40;
            if (v22)
            {
                const bool v23 = (loop_v13.m_snd.m_fst == 0);
                bool v24;
                if (v23)
                {
                    v24 = true;
                }
                else
                {
                    v24 = false;
                }

                const bool v25 = (v24 == true);
                bool v30;
                unsigned char v31;
                size_t v32;
                size_t v33;
                if (v25)
                {
                    v30 = true;
                    v31 = loop_v13.m_fst;
                    v32 = 0;
                    v33 = input.m_harmonic.m_pitchOrder[v15];
                }
                else
                {
                    const size_t v26 = static_cast<size_t>(loop_v13.m_fst);
                    const size_t v27 = (v26 + 1);
                    const unsigned char v28 = static_cast<unsigned char>((static_cast<unsigned long long>(v27)) & 63ULL);
                    const size_t v29 = (loop_v13.m_snd.m_fst < 1 ? 0 : loop_v13.m_snd.m_fst - 1);
                    v30 = false;
                    v31 = v28;
                    v32 = v29;
                    v33 = loop_v13.m_snd.m_snd;
                }

                v37 = v30;
                v38 = v31;
                v39 = v32;
                v40 = v33;
            }
            else
            {
                const size_t v34 = static_cast<size_t>(loop_v13.m_fst);
                const size_t v35 = (v34 + 1);
                const unsigned char v36 = static_cast<unsigned char>((static_cast<unsigned long long>(v35)) & 63ULL);
                v37 = false;
                v38 = v36;
                v39 = loop_v13.m_snd.m_fst;
                v40 = loop_v13.m_snd.m_snd;
            }

            loop_v13.m_fst = v38;
            loop_v13.m_snd.m_fst = v39;
            loop_v13.m_snd.m_snd = v40;
            if (v37)
            {
                break;
            }
        }

        const std::int64_t v41 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_harmonic.m_entries[loop_v13.m_snd.m_snd])));
        const double v42 = static_cast<double>(v41);
        const unsigned char v43 = (input.m_lens & input.m_slice);
        [[maybe_unused]] unsigned char loop_v44;
        loop_v44 = static_cast<unsigned char>(1ULL);
        for (std::size_t v45 = 0; v45 < 6; ++v45)
        {
            const bool v46 = (((static_cast<unsigned long long>(input.m_lens) >> v45) & 1u) != 0);
            const bool v47 = (v46 == true);
            unsigned char v49;
            if (v47)
            {
                v49 = loop_v44;
            }
            else
            {
                const unsigned char v48 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v44) << 1 : 0ULL) & 127ULL);
                v49 = v48;
            }

            loop_v44 = v49;
        }

        const size_t v50 = static_cast<size_t>(loop_v44);
        const size_t v51 = (v50 < 1 ? 0 : v50 - 1);
        const bool v52 = (input.m_rank <= v51);
        size_t v54;
        if (v52)
        {
            v54 = input.m_rank;
        }
        else
        {
            const size_t v53 = (v50 < 1 ? 0 : v50 - 1);
            v54 = v53;
        }

        const size_t v55 = static_cast<size_t>(v43);
        struct loop_v56_Type
        {
            unsigned char m_fst;
            struct
            {
                size_t m_fst;
                size_t m_snd;
            } m_snd;

        };

        [[maybe_unused]] loop_v56_Type loop_v56;
        loop_v56.m_fst = static_cast<unsigned char>(0ULL);
        loop_v56.m_snd.m_fst = v54;
        loop_v56.m_snd.m_snd = v55;
        for (std::size_t v57 = 0; v57 < 64; ++v57)
        {
            const size_t v58 = static_cast<size_t>(loop_v56.m_fst);
            const unsigned char v59 = static_cast<unsigned char>(input.m_harmonic.m_pitchOrder[v58]);
            const unsigned char v60 = (input.m_lens & v59);
            const size_t v61 = static_cast<size_t>(v60);
            const size_t v62 = static_cast<size_t>(v43);
            const bool v63 = (v61 == v62);
            bool v64;
            if (v63)
            {
                v64 = true;
            }
            else
            {
                v64 = false;
            }

            const bool v65 = (v64 == true);
            bool v80;
            unsigned char v81;
            size_t v82;
            size_t v83;
            if (v65)
            {
                const bool v66 = (loop_v56.m_snd.m_fst == 0);
                bool v67;
                if (v66)
                {
                    v67 = true;
                }
                else
                {
                    v67 = false;
                }

                const bool v68 = (v67 == true);
                bool v73;
                unsigned char v74;
                size_t v75;
                size_t v76;
                if (v68)
                {
                    v73 = true;
                    v74 = loop_v56.m_fst;
                    v75 = 0;
                    v76 = input.m_harmonic.m_pitchOrder[v58];
                }
                else
                {
                    const size_t v69 = static_cast<size_t>(loop_v56.m_fst);
                    const size_t v70 = (v69 + 1);
                    const unsigned char v71 = static_cast<unsigned char>((static_cast<unsigned long long>(v70)) & 63ULL);
                    const size_t v72 = (loop_v56.m_snd.m_fst < 1 ? 0 : loop_v56.m_snd.m_fst - 1);
                    v73 = false;
                    v74 = v71;
                    v75 = v72;
                    v76 = loop_v56.m_snd.m_snd;
                }

                v80 = v73;
                v81 = v74;
                v82 = v75;
                v83 = v76;
            }
            else
            {
                const size_t v77 = static_cast<size_t>(loop_v56.m_fst);
                const size_t v78 = (v77 + 1);
                const unsigned char v79 = static_cast<unsigned char>((static_cast<unsigned long long>(v78)) & 63ULL);
                v80 = false;
                v81 = v79;
                v82 = loop_v56.m_snd.m_fst;
                v83 = loop_v56.m_snd.m_snd;
            }

            loop_v56.m_fst = v81;
            loop_v56.m_snd.m_fst = v82;
            loop_v56.m_snd.m_snd = v83;
            if (v80)
            {
                break;
            }
        }

        const double v84 = (v42 + std::get<2>(std::get<1>(input.m_harmonic.m_entries[loop_v56.m_snd.m_snd])));
        return v84;
    }

    template<typename Field0>
    struct InputView
    {
        const Field0& m_harmonic;
        unsigned char m_lens;
        unsigned char m_slice;
        size_t m_rank;
    };

    template<typename Field0>
    static double EvaluateFields(const Field0& field0, unsigned char field1, unsigned char field2, size_t field3)
    {
        return Evaluate(InputView<Field0>{field0, field1, field2, field3});
    }

};
