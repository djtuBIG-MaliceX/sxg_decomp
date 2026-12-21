// sub_2E72C @ 0x2e72c size 0x2ef
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl sub_2E72C(int a1, int a2)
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
  __m64 v14; // mm0
  __m64 v15; // mm0
  __m64 v16; // mm0
  __m64 v17; // mm0
  __m64 v18; // mm0
  __m64 v19; // mm1
  __m64 v20; // mm0
  __m64 v21; // mm0
  __m64 v22; // mm1
  __m64 v23; // mm0
  __m64 v24; // mm0
  __m64 v25; // mm1
  __m64 v26; // mm0
  __m64 v27; // mm0
  __m64 v28; // mm1
  __m64 v29; // mm0
  __m64 v30; // mm0
  __m64 v31; // mm1
  __m64 v32; // mm0
  __m64 v33; // mm1
  __m64 v34; // mm1
  __m64 v35; // mm1
  __m64 v36; // mm0
  __m64 v37; // mm0
  __m64 v38; // mm4
  __m64 v39; // mm1
  __m64 v40; // mm1
  __m64 v41; // mm5
  __m64 v42; // mm2
  __m64 v43; // mm2
  __m64 v44; // mm2
  __m64 v45; // mm7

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
    v14 = _m_psradi(_m_pmaddwd(v13, (__m64)qword_CC5B8), 6u);
    v15 = _m_psradi(_m_pmaddwd(_m_packssdw(v14, v14), (__m64)qword_CC5C0), 7u);
    v16 = _m_psradi(_m_pmaddwd(_m_packssdw(v15, v15), (__m64)qword_CC5C8), 7u);
    v17 = _m_psradi(_m_pmaddwd(_m_packssdw(v16, v16), (__m64)qword_CC5D0), 7u);
    v18 = _m_packssdw(v17, v17);
    v19 = _m_psradi(_m_pmaddwd(v18, (__m64)qword_CC600), 9u);
    v20 = _m_psradi(_m_pmaddwd(v18, (__m64)qword_CC5D8), 7u);
    v21 = _m_packssdw(v20, v20);
    v22 = _m_paddd(v19, _m_psradi(_m_pmaddwd(v21, (__m64)qword_CC608), 9u));
    v23 = _m_psradi(_m_pmaddwd(v21, (__m64)qword_CC5E0), 7u);
    v24 = _m_packssdw(v23, v23);
    v25 = _m_paddd(v22, _m_psradi(_m_pmaddwd(v24, (__m64)qword_CC610), 9u));
    v26 = _m_psradi(_m_pmaddwd(v24, (__m64)qword_CC5E8), 7u);
    v27 = _m_packssdw(v26, v26);
    v28 = _m_paddd(v25, _m_psradi(_m_pmaddwd(v27, (__m64)qword_CC618), 9u));
    v29 = _m_psradi(_m_pmaddwd(v27, (__m64)qword_CC5F0), 7u);
    v30 = _m_packssdw(v29, v29);
    v31 = _m_paddd(v28, _m_psradi(_m_pmaddwd(v30, unk_CC620), 9u));
    v32 = _m_psradi(_m_pmaddwd(v30, (__m64)qword_CC5F8), 7u);
    v33 = _m_paddd(v31, _m_psradi(_m_pmaddwd(_m_packssdw(v32, v32), *(__m64 *)((char *)&dword_CC626 + 2)), 9u));
    v34 = _m_psradi(_m_pmaddwd(_m_packssdw(v33, v33), (__m64)qword_CC630), 9u);
    v35 = _m_packssdw(v34, v34);
    v36 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v35, (__m64)qword_CC638),
              _m_pmaddwd(
                _m_punpcklwd(_mm_cvtsi32_si64(HIDWORD(qword_CC7B8)), _mm_cvtsi32_si64(qword_CC7C0)),
                (__m64)qword_CC640)),
            9u);
    v37 = _m_packssdw(v36, v36);
    HIDWORD(qword_CC7B8) = _mm_cvtsi64_si32(v35);
    v38 = _mm_cvtsi32_si64(qword_CC7C0);
    v39 = _m_psradi(
            _m_paddd(
              _m_paddd(
                _m_pmaddwd(v37, (__m64)qword_CC648),
                _m_pmaddwd(_m_punpcklwd(v38, _mm_cvtsi32_si64(HIDWORD(qword_CC7C0))), (__m64)qword_CC650)),
              _m_pmaddwd(_m_punpcklwd(_mm_cvtsi32_si64(dword_CC7C8), _mm_cvtsi32_si64(dword_CC7CC)), (__m64)qword_CC658)),
            9u);
    v40 = _m_packssdw(v39, v39);
    HIDWORD(qword_CC7C0) = _mm_cvtsi64_si32(v38);
    LODWORD(qword_CC7C0) = _mm_cvtsi64_si32(_m_paddsw(v37, _m_psrlwi(v37, 0xFu)));
    v41 = _mm_cvtsi32_si64(dword_CC7C8);
    v42 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v40, (__m64)qword_CC660),
              _m_pmaddwd(_m_punpcklwd(v41, _mm_cvtsi32_si64(qword_CC7D0)), (__m64)qword_CC668)),
            9u);
    v43 = _m_packssdw(v42, v42);
    v44 = _m_paddsw(v43, _m_psrlwi(v43, 0xFu));
    dword_CC7C8 = _mm_cvtsi64_si32(_m_paddsw(v40, _m_psrlwi(v40, 0xFu)));
    dword_CC7CC = _mm_cvtsi64_si32(v41);
    LODWORD(qword_CC7D0) = _mm_cvtsi64_si32(v44);
    v45 = _m_psradi(_m_pmaddwd(_m_punpcklwd(v6, _m_punpcklwd(v44, v44)), (__m64)qword_CC670), 9u);
    v4 = _m_psllwi(_m_pmulhw(_m_packssdw(v45, v45), (__m64)qword_CC7A0), 1u);
    qword_CC7A0 = (__int64)_m_paddsw(
                             _m_psllwi(_m_pmulhw((__m64)qword_CC7A0, *(__m64 *)((char *)&dword_CC67E + 2)), 1u),
                             unk_CC678);
    ++v3;
    --a2;
  }
  LODWORD(qword_CC7A8) = _mm_cvtsi64_si32(v4);
  _m_empty();
}

