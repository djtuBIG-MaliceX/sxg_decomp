// sub_2EA1C @ 0x2ea1c size 0x201
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl sub_2EA1C(int a1, int a2)
{
  unsigned int *v3; // edi
  __m64 v4; // mm7
  __m64 v5; // mm0
  __m64 v6; // mm7
  __m64 v7; // mm1
  __m64 v8; // mm1
  __m64 v9; // mm0
  __m64 v10; // mm0
  __m64 v11; // mm2
  __m64 v12; // mm2
  __m64 v13; // mm2
  __m64 v14; // mm1
  __m64 v15; // mm0
  __m64 v16; // mm0
  __m64 v17; // mm4
  __m64 v18; // mm1
  __m64 v19; // mm1
  __m64 v20; // mm5
  __m64 v21; // mm2
  __m64 v22; // mm2
  __m64 v23; // mm2
  __m64 v24; // mm7

  v3 = (unsigned int *)(a1 + 24576);
  v4 = _mm_cvtsi32_si64(qword_CC7A8);
  while ( a2 != 0 )
  {
    v5 = _mm_cvtsi32_si64(*v3);
    *v3 = _mm_cvtsi64_si32(v4);
    v6 = v5;
    v7 = _m_psradi(_m_pmaddwd(v5, (__m64)qword_CC590), 0xAu);
    v8 = _m_packssdw(v7, v7);
    v9 = _m_psradi(
           _m_paddd(
             _m_pmaddwd(v8, (__m64)qword_CC598),
             _m_pmaddwd(
               _m_punpcklwd(_mm_cvtsi32_si64(qword_CC7B0), _mm_cvtsi32_si64(HIDWORD(qword_CC7B0))),
               (__m64)qword_CC5A0)),
           9u);
    v10 = _m_packssdw(v9, v9);
    v11 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v10, (__m64)qword_CC5A8),
              _m_pmaddwd(
                _m_punpcklwd(_mm_cvtsi32_si64(HIDWORD(qword_CC7B0)), _mm_cvtsi32_si64(qword_CC7B8)),
                (__m64)qword_CC5B0)),
            9u);
    v12 = _m_packssdw(v11, v11);
    v13 = _m_paddsw(v12, _m_psrlwi(v12, 0xFu));
    HIDWORD(qword_CC7B0) = _mm_cvtsi64_si32(_m_paddsw(v10, _m_psrlwi(v10, 0xFu)));
    LODWORD(qword_CC7B0) = _mm_cvtsi64_si32(v8);
    LODWORD(qword_CC7B8) = _mm_cvtsi64_si32(v13);
    v14 = _m_pslldi(v13, 1u);
    v15 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v14, (__m64)qword_CC638),
              _m_pmaddwd(
                _m_punpcklwd(_mm_cvtsi32_si64(HIDWORD(qword_CC7B8)), _mm_cvtsi32_si64(qword_CC7C0)),
                (__m64)qword_CC640)),
            9u);
    v16 = _m_packssdw(v15, v15);
    HIDWORD(qword_CC7B8) = _mm_cvtsi64_si32(v14);
    v17 = _mm_cvtsi32_si64(qword_CC7C0);
    v18 = _m_psradi(
            _m_paddd(
              _m_paddd(
                _m_pmaddwd(v16, (__m64)qword_CC648),
                _m_pmaddwd(_m_punpcklwd(v17, _mm_cvtsi32_si64(HIDWORD(qword_CC7C0))), (__m64)qword_CC650)),
              _m_pmaddwd(_m_punpcklwd(_mm_cvtsi32_si64(dword_CC7C8), _mm_cvtsi32_si64(dword_CC7CC)), (__m64)qword_CC658)),
            9u);
    v19 = _m_packssdw(v18, v18);
    HIDWORD(qword_CC7C0) = _mm_cvtsi64_si32(v17);
    LODWORD(qword_CC7C0) = _mm_cvtsi64_si32(_m_paddsw(v16, _m_psrlwi(v16, 0xFu)));
    v20 = _mm_cvtsi32_si64(dword_CC7C8);
    v21 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v19, (__m64)qword_CC660),
              _m_pmaddwd(_m_punpcklwd(v20, _mm_cvtsi32_si64(qword_CC7D0)), (__m64)qword_CC668)),
            9u);
    v22 = _m_packssdw(v21, v21);
    v23 = _m_paddsw(v22, _m_psrlwi(v22, 0xFu));
    dword_CC7C8 = _mm_cvtsi64_si32(_m_paddsw(v19, _m_psrlwi(v19, 0xFu)));
    dword_CC7CC = _mm_cvtsi64_si32(v20);
    LODWORD(qword_CC7D0) = _mm_cvtsi64_si32(v23);
    v24 = _m_psradi(_m_pmaddwd(_m_punpcklwd(v6, _m_punpcklwd(v23, v23)), (__m64)qword_CC670), 9u);
    v4 = _m_psllwi(_m_pmulhw(_m_packssdw(v24, v24), (__m64)qword_CC7A0), 1u);
    qword_CC7A0 = (__int64)_m_paddsw(
                             _m_psllwi(_m_pmulhw((__m64)qword_CC7A0, *(__m64 *)((char *)&dword_CC67E + 2)), 1u),
                             unk_CC678);
    ++v3;
    --a2;
  }
  LODWORD(qword_CC7A8) = _mm_cvtsi64_si32(v4);
  _m_empty();
}

