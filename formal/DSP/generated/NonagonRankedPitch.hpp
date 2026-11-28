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
        const size_t v8 = (static_cast<size_t>(v7) - static_cast<size_t>(1));
        const bool v9 = (input.m_rank <= v8);
        size_t v11;
        if (v9)
        {
            v11 = input.m_rank;
        }
        else
        {
            const size_t v10 = (static_cast<size_t>(v7) - static_cast<size_t>(1));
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
            bool v35;
            unsigned char v36;
            size_t v37;
            size_t v38;
            if (v22)
            {
                const bool v23 = (loop_v13.m_snd.m_fst == 0);
                bool v28;
                unsigned char v29;
                size_t v30;
                size_t v31;
                if (v23)
                {
                    v28 = true;
                    v29 = loop_v13.m_fst;
                    v30 = 0;
                    v31 = input.m_harmonic.m_pitchOrder[v15];
                }
                else
                {
                    const size_t v24 = static_cast<size_t>(loop_v13.m_fst);
                    const size_t v25 = (static_cast<size_t>(v24) + static_cast<size_t>(1));
                    const unsigned char v26 = static_cast<unsigned char>((static_cast<unsigned long long>(v25)) & 63ULL);
                    const size_t v27 = (static_cast<size_t>(loop_v13.m_snd.m_fst) - static_cast<size_t>(1));
                    v28 = false;
                    v29 = v26;
                    v30 = v27;
                    v31 = loop_v13.m_snd.m_snd;
                }

                v35 = v28;
                v36 = v29;
                v37 = v30;
                v38 = v31;
            }
            else
            {
                const size_t v32 = static_cast<size_t>(loop_v13.m_fst);
                const size_t v33 = (static_cast<size_t>(v32) + static_cast<size_t>(1));
                const unsigned char v34 = static_cast<unsigned char>((static_cast<unsigned long long>(v33)) & 63ULL);
                v35 = false;
                v36 = v34;
                v37 = loop_v13.m_snd.m_fst;
                v38 = loop_v13.m_snd.m_snd;
            }

            loop_v13.m_fst = v36;
            loop_v13.m_snd.m_fst = v37;
            loop_v13.m_snd.m_snd = v38;
            if (v35)
            {
                break;
            }
        }

        const std::int64_t v39 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_harmonic.m_entries[loop_v13.m_snd.m_snd])));
        const double v40 = static_cast<double>(v39);
        const unsigned char v41 = (input.m_lens & input.m_slice);
        [[maybe_unused]] unsigned char loop_v42;
        loop_v42 = static_cast<unsigned char>(1ULL);
        for (std::size_t v43 = 0; v43 < 6; ++v43)
        {
            const bool v44 = (((static_cast<unsigned long long>(input.m_lens) >> v43) & 1u) != 0);
            const bool v45 = (v44 == true);
            unsigned char v47;
            if (v45)
            {
                v47 = loop_v42;
            }
            else
            {
                const unsigned char v46 = static_cast<unsigned char>((1 < 7 ? static_cast<unsigned long long>(loop_v42) << 1 : 0ULL) & 127ULL);
                v47 = v46;
            }

            loop_v42 = v47;
        }

        const size_t v48 = static_cast<size_t>(loop_v42);
        const size_t v49 = (static_cast<size_t>(v48) - static_cast<size_t>(1));
        const bool v50 = (input.m_rank <= v49);
        size_t v52;
        if (v50)
        {
            v52 = input.m_rank;
        }
        else
        {
            const size_t v51 = (static_cast<size_t>(v48) - static_cast<size_t>(1));
            v52 = v51;
        }

        const size_t v53 = static_cast<size_t>(v41);
        struct loop_v54_Type
        {
            unsigned char m_fst;
            struct
            {
                size_t m_fst;
                size_t m_snd;
            } m_snd;

        };

        [[maybe_unused]] loop_v54_Type loop_v54;
        loop_v54.m_fst = static_cast<unsigned char>(0ULL);
        loop_v54.m_snd.m_fst = v52;
        loop_v54.m_snd.m_snd = v53;
        for (std::size_t v55 = 0; v55 < 64; ++v55)
        {
            const size_t v56 = static_cast<size_t>(loop_v54.m_fst);
            const unsigned char v57 = static_cast<unsigned char>(input.m_harmonic.m_pitchOrder[v56]);
            const unsigned char v58 = (input.m_lens & v57);
            const size_t v59 = static_cast<size_t>(v58);
            const size_t v60 = static_cast<size_t>(v41);
            const bool v61 = (v59 == v60);
            bool v62;
            if (v61)
            {
                v62 = true;
            }
            else
            {
                v62 = false;
            }

            const bool v63 = (v62 == true);
            bool v76;
            unsigned char v77;
            size_t v78;
            size_t v79;
            if (v63)
            {
                const bool v64 = (loop_v54.m_snd.m_fst == 0);
                bool v69;
                unsigned char v70;
                size_t v71;
                size_t v72;
                if (v64)
                {
                    v69 = true;
                    v70 = loop_v54.m_fst;
                    v71 = 0;
                    v72 = input.m_harmonic.m_pitchOrder[v56];
                }
                else
                {
                    const size_t v65 = static_cast<size_t>(loop_v54.m_fst);
                    const size_t v66 = (static_cast<size_t>(v65) + static_cast<size_t>(1));
                    const unsigned char v67 = static_cast<unsigned char>((static_cast<unsigned long long>(v66)) & 63ULL);
                    const size_t v68 = (static_cast<size_t>(loop_v54.m_snd.m_fst) - static_cast<size_t>(1));
                    v69 = false;
                    v70 = v67;
                    v71 = v68;
                    v72 = loop_v54.m_snd.m_snd;
                }

                v76 = v69;
                v77 = v70;
                v78 = v71;
                v79 = v72;
            }
            else
            {
                const size_t v73 = static_cast<size_t>(loop_v54.m_fst);
                const size_t v74 = (static_cast<size_t>(v73) + static_cast<size_t>(1));
                const unsigned char v75 = static_cast<unsigned char>((static_cast<unsigned long long>(v74)) & 63ULL);
                v76 = false;
                v77 = v75;
                v78 = loop_v54.m_snd.m_fst;
                v79 = loop_v54.m_snd.m_snd;
            }

            loop_v54.m_fst = v77;
            loop_v54.m_snd.m_fst = v78;
            loop_v54.m_snd.m_snd = v79;
            if (v76)
            {
                break;
            }
        }

        const double v80 = (v40 + std::get<2>(std::get<1>(input.m_harmonic.m_entries[loop_v54.m_snd.m_snd])));
        return v80;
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
