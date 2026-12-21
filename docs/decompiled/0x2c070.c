// sub_2C070 @ 0x2c070 size 0x26f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl sub_2C070(int a1, int a2)
{
  int v3; // esi
  __int16 v4; // cx
  __m64 v5; // mm1
  __m64 v6; // mm5
  __m64 v7; // mm7
  __m64 v8; // mm4
  __m64 v9; // mm6
  __m64 v10; // mm5
  __m64 v11; // mm7
  __m64 v12; // mm0
  __m64 v13; // mm3
  __m64 v14; // mm0
  __m64 v15; // mm1
  __m64 v16; // mm0
  __m64 v17; // mm0
  __m64 v18; // mm1
  __m64 v19; // mm0
  __m64 v20; // mm2
  __m64 v21; // mm0
  __m64 v22; // mm0
  __m64 v23; // mm2
  __m64 v24; // mm5
  __m64 v25; // mm7
  __m64 v26; // mm6
  __m64 v27; // mm0
  __m64 v28; // mm0
  __m64 v29; // mm1
  __m64 v30; // mm0
  __m64 v31; // mm0
  __m64 v32; // mm1
  __m64 v33; // mm0
  __m64 v34; // mm2
  __m64 v35; // mm0
  __m64 v36; // mm0
  __m64 v37; // mm2
  __m64 v38; // mm0
  __m64 v39; // mm1
  __m64 v40; // mm7
  __m64 v41; // mm6
  __m64 v42; // mm7
  __m64 v43; // mm0
  __m64 v44; // mm7
  __m64 v45; // mm0
  __m64 v46; // mm7

  v3 = a1 + 24576;
  v4 = dword_CC840;
  while ( a2 > 0 )
  {
    v5 = *(__m64 *)(v3 + 8);
    v6 = _m_por(_mm_cvtsi32_si64(qword_CC7A0), _m_psllqi(*(__m64 *)v3, 0x20u));
    v7 = *(__m64 *)(v3 + 4);
    v8 = _m_punpcklwd(v6, *(__m64 *)v3);
    v9 = _m_punpcklwd(v7, v5);
    v10 = _m_pmaddwd(_m_punpckhwd(v6, *(__m64 *)v3), (__m64)qword_CC590);
    v11 = _m_pmaddwd(_m_punpckhwd(v7, v5), (__m64)qword_CC590);
    LODWORD(qword_CC7A0) = _mm_cvtsi64_si32(_m_psrlqi(v5, 0x20u));
    v12 = _mm_cvtsi32_si64(qword_CC7A8);
    v13 = _m_punpcklwd(v12, v12);
    v14 = _m_psradi(_m_paddd(_m_pmaddwd(v13, (__m64)qword_CC598), _m_pmaddwd(v8, (__m64)qword_CC590)), 9u);
    v15 = _m_packssdw(v14, v14);
    v16 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v15, v15), (__m64)qword_CC598), v10), 9u);
    v17 = _m_packssdw(v16, v16);
    v18 = _m_punpcklwd(v15, v17);
    v19 = _m_psradi(
            _m_paddd(_m_pmaddwd(_m_punpcklwd(v17, v17), (__m64)qword_CC598), _m_pmaddwd(v9, (__m64)qword_CC590)),
            9u);
    v20 = _m_packssdw(v19, v19);
    v21 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v20, v20), (__m64)qword_CC598), v11), 9u);
    v22 = _m_packssdw(v21, v21);
    v23 = _m_punpcklwd(v20, v22);
    LODWORD(qword_CC7A8) = _mm_cvtsi64_si32(_m_paddsw(v22, _m_psrlwi(v22, 0xFu)));
    v24 = _m_pmaddwd(v18, (__m64)qword_CC5A0);
    v25 = _m_pmaddwd(v23, (__m64)qword_CC5A0);
    v26 = _m_pmaddwd(
            _m_por(_m_pand(v23, (__m64)0xFFFF0000FFFFLL), _m_pand(v18, (__m64)0xFFFF0000FFFF0000uLL)),
            (__m64)qword_CC5A8);
    v27 = _mm_cvtsi32_si64(qword_CC7B0);
    v28 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(_m_punpcklwd(v27, v27), (__m64)qword_CC5B0),
              _m_pmaddwd(
                _m_por(_m_pand(v18, (__m64)0xFFFF0000FFFFLL), _m_pand(v13, (__m64)0xFFFF0000FFFF0000uLL)),
                (__m64)qword_CC5A8)),
            9u);
    v29 = _m_packssdw(v28, v28);
    v30 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v29, v29), (__m64)qword_CC5B0), v24), 9u);
    v31 = _m_packssdw(v30, v30);
    v32 = _m_punpcklwd(v29, v31);
    v33 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v31, v31), (__m64)qword_CC5B0), v26), 9u);
    v34 = _m_packssdw(v33, v33);
    v35 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v34, v34), (__m64)qword_CC5B0), v25), 9u);
    v36 = _m_packssdw(v35, v35);
    v37 = _m_punpcklwd(v34, v36);
    LODWORD(qword_CC7B0) = _mm_cvtsi64_si32(_m_paddsw(v36, _m_psrlwi(v36, 0xFu)));
    v38 = _m_punpckldq(v32, v37);
    v39 = _m_punpckhdq(v32, v37);
    v40.m64_u64 = qword_CC810;
    v41 = _m_punpcklwd(v40, v40);
    v42 = _m_punpckhwd(v40, v40);
    *(__m64 *)v3 = _m_psllwi(_m_pmulhw(_m_punpcklwd(v38, v39), v41), 1u);
    *(__m64 *)(v3 + 8) = _m_psllwi(_m_pmulhw(_m_punpckhwd(v38, v39), v42), 1u);
    v43 = _m_paddsw(_m_psllwi(_m_pmulhw(v42, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v44 = _m_paddsw(_m_psllwi(_m_pmulhw(v43, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v45 = _m_por(_m_psrlqi(v43, 0x10u), v44);
    v46 = _m_paddsw(_m_psllwi(_m_pmulhw(v44, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    qword_CC810 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v45, 0x10u), v46), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v46, (__m64)qword_CC740), 1u), (__m64)qword_CC748));
    v3 += 16;
    a2 -= 4;
    v4 += 4;
  }
  dword_CC840 = v4 & 0x7FFC;
  _m_empty();
}

