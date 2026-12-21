// sub_2C2E0 @ 0x2c2e0 size 0x51b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl __spoils<ecx> sub_2C2E0(int a1, int a2)
{
  __m64 *v3; // edi
  int v4; // esi
  __int16 v5; // cx
  __m64 v6; // mm1
  __m64 v7; // mm5
  __m64 v8; // mm7
  __m64 v9; // mm4
  __m64 v10; // mm6
  __m64 v11; // mm5
  __m64 v12; // mm7
  __m64 v13; // mm0
  __m64 v14; // mm3
  __m64 v15; // mm0
  __m64 v16; // mm1
  __m64 v17; // mm0
  __m64 v18; // mm0
  __m64 v19; // mm1
  __m64 v20; // mm0
  __m64 v21; // mm2
  __m64 v22; // mm0
  __m64 v23; // mm0
  __m64 v24; // mm2
  __m64 v25; // mm5
  __m64 v26; // mm7
  __m64 v27; // mm6
  __m64 v28; // mm0
  __m64 v29; // mm0
  __m64 v30; // mm1
  __m64 v31; // mm0
  __m64 v32; // mm0
  __m64 v33; // mm1
  __m64 v34; // mm0
  __m64 v35; // mm2
  __m64 v36; // mm0
  __m64 v37; // mm0
  __m64 v38; // mm2
  __m64 v39; // mm2
  __m64 v40; // mm5
  __m64 v41; // mm6
  __m64 v42; // mm5
  __m64 v43; // mm6
  __m64 v44; // mm5
  __m64 v45; // mm5
  int v46; // eax
  __m64 v47; // mm5
  __m64 v48; // mm5
  int v49; // eax
  __m64 v50; // mm1
  __m64 v51; // mm4
  __m64 v52; // mm7
  __m64 v53; // mm6
  __m64 v54; // mm7
  __m64 v55; // mm0
  __m64 v56; // mm7
  __m64 v57; // mm0
  __m64 v58; // mm7

  v3 = (__m64 *)dword_CBBA0;
  v4 = a1 + 24576;
  v5 = dword_CC83C;
  while ( a2 > 0 )
  {
    v6 = *(__m64 *)(v4 + 8);
    v7 = _m_por(_mm_cvtsi32_si64(qword_CC7A0), _m_psllqi(*(__m64 *)v4, 0x20u));
    v8 = *(__m64 *)(v4 + 4);
    v9 = _m_punpcklwd(v7, *(__m64 *)v4);
    v10 = _m_punpcklwd(v8, v6);
    v11 = _m_pmaddwd(_m_punpckhwd(v7, *(__m64 *)v4), (__m64)qword_CC590);
    v12 = _m_pmaddwd(_m_punpckhwd(v8, v6), (__m64)qword_CC590);
    LODWORD(qword_CC7A0) = _mm_cvtsi64_si32(_m_psrlqi(v6, 0x20u));
    v13 = _mm_cvtsi32_si64(qword_CC7A8);
    v14 = _m_punpcklwd(v13, v13);
    v15 = _m_psradi(_m_paddd(_m_pmaddwd(v14, (__m64)qword_CC598), _m_pmaddwd(v9, (__m64)qword_CC590)), 9u);
    v16 = _m_packssdw(v15, v15);
    v17 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v16, v16), (__m64)qword_CC598), v11), 9u);
    v18 = _m_packssdw(v17, v17);
    v19 = _m_punpcklwd(v16, v18);
    v20 = _m_psradi(
            _m_paddd(_m_pmaddwd(_m_punpcklwd(v18, v18), (__m64)qword_CC598), _m_pmaddwd(v10, (__m64)qword_CC590)),
            9u);
    v21 = _m_packssdw(v20, v20);
    v22 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v21, v21), (__m64)qword_CC598), v12), 9u);
    v23 = _m_packssdw(v22, v22);
    v24 = _m_punpcklwd(v21, v23);
    LODWORD(qword_CC7A8) = _mm_cvtsi64_si32(_m_paddsw(v23, _m_psrlwi(v23, 0xFu)));
    v25 = _m_pmaddwd(v19, (__m64)qword_CC5A0);
    v26 = _m_pmaddwd(v24, (__m64)qword_CC5A0);
    v27 = _m_pmaddwd(
            _m_por(_m_pand(v24, (__m64)0xFFFF0000FFFFLL), _m_pand(v19, (__m64)0xFFFF0000FFFF0000uLL)),
            (__m64)qword_CC5A8);
    v28 = _mm_cvtsi32_si64(qword_CC7B0);
    v29 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(_m_punpcklwd(v28, v28), (__m64)qword_CC5B0),
              _m_pmaddwd(
                _m_por(_m_pand(v19, (__m64)0xFFFF0000FFFFLL), _m_pand(v14, (__m64)0xFFFF0000FFFF0000uLL)),
                (__m64)qword_CC5A8)),
            9u);
    v30 = _m_packssdw(v29, v29);
    v31 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v30, v30), (__m64)qword_CC5B0), v25), 9u);
    v32 = _m_packssdw(v31, v31);
    v33 = _m_punpcklwd(v30, v32);
    v34 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v32, v32), (__m64)qword_CC5B0), v27), 9u);
    v35 = _m_packssdw(v34, v34);
    v36 = _m_psradi(_m_paddd(_m_pmaddwd(_m_punpcklwd(v35, v35), (__m64)qword_CC5B0), v26), 9u);
    v37 = _m_packssdw(v36, v36);
    v38 = _m_punpcklwd(v35, v37);
    LODWORD(qword_CC7B0) = _mm_cvtsi64_si32(_m_paddsw(v37, _m_psrlwi(v37, 0xFu)));
    qword_CC7B8 = (__int64)_m_punpckldq(v33, v38);
    qword_CC7C0 = (__int64)_m_punpckhdq(v33, v38);
    v39 = _m_paddw(0, *(__m64 *)((char *)&dword_CC67E + 2));
    v40.m64_u64 = qword_CC7E0;
    qword_CC7E0 = *(__int64 *)((char *)v3
                             + 2 * ((v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v39, 0x10u))) & 0x7FFF));
    v41 = _m_por(_m_psrlqi(v40, 0x30u), _m_psllqi((__m64)qword_CC7E0, 0x10u));
    qword_CC7E8 = (__int64)_m_packssdw(
                             _m_psradi(_m_pmaddwd(_m_punpcklwd(v41, (__m64)qword_CC7E0), (__m64)qword_CC690), 9u),
                             _m_psradi(_m_pmaddwd(_m_punpckhwd(v41, (__m64)qword_CC7E0), (__m64)qword_CC690), 9u));
    qword_CC7F0 = *(__int64 *)((char *)v3
                             + 2 * ((v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v39, 0x30u))) & 0x7FFF));
    v42.m64_u64 = qword_CC7F8;
    qword_CC7F8 = *(__int64 *)((char *)v3 + 2 * ((v5 + (unsigned __int16)_mm_cvtsi64_si32(v39)) & 0x7FFF));
    v43 = _m_por(_m_psrlqi(v42, 0x30u), _m_psllqi((__m64)qword_CC7F8, 0x10u));
    qword_CC800 = (__int64)_m_packssdw(
                             _m_psradi(_m_pmaddwd(_m_punpcklwd(v43, (__m64)qword_CC7F8), (__m64)qword_CC6A0), 9u),
                             _m_psradi(_m_pmaddwd(_m_punpckhwd(v43, (__m64)qword_CC7F8), (__m64)qword_CC6A0), 9u));
    qword_CC808 = *(__int64 *)((char *)v3
                             + 2 * ((v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v39, 0x20u))) & 0x7FFF));
    v44 = _m_paddsw(
            _m_paddsw(
              _m_psllwi(_m_pmulhw((__m64)qword_CC7C0, (__m64)qword_CC6B0), 1u),
              _m_psllwi(_m_pmulhw((__m64)qword_CC800, (__m64)qword_CC6B8), 1u)),
            _m_psllwi(_m_pmulhw((__m64)qword_CC7E8, (__m64)qword_CC6C0), 1u));
    v45 = _m_paddsw(v44, _m_psllwi(_m_psrlwi(v44, 0xFu), 1u));
    v46 = (v5 + (_WORD)dword_CC6C8) & 0x7FFC;
    *(__m64 *)((char *)v3 + 2 * v46) = v45;
    if ( v46 == 0 )
      v3[0x2000].m64_u64 = (unsigned __int64)v45;
    v47 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(_m_psllwi(_m_pmulhw((__m64)qword_CC7C0, (__m64)qword_CC6D0), 1u), (__m64)qword_CC7B8),
              _m_psllwi(_m_pmulhw((__m64)qword_CC800, (__m64)qword_CC6D8), 1u)),
            _m_psllwi(_m_pmulhw((__m64)qword_CC7E8, (__m64)qword_CC6E0), 1u));
    v48 = _m_paddsw(v47, _m_psllwi(_m_psrlwi(v47, 0xFu), 1u));
    v49 = (v5 + (_WORD)dword_CC6E8) & 0x7FFC;
    *(__m64 *)((char *)v3 + 2 * v49) = v48;
    if ( v49 == 0 )
      v3[0x2000].m64_u64 = (unsigned __int64)v48;
    v50 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  _m_psllwi(_m_pmulhw((__m64)qword_CC6F8, (__m64)qword_CC7C0), 1u),
                  _m_psllwi(_m_pmulhw((__m64)qword_CC708, (__m64)qword_CC7B8), 1u)),
                _m_psllwi(_m_pmulhw((__m64)qword_CC718, (__m64)qword_CC7E0), 1u)),
              _m_psllwi(_m_pmulhw((__m64)qword_CC728, (__m64)qword_CC808), 1u)),
            _m_psllwi(_m_pmulhw((__m64)qword_CC738, (__m64)qword_CC7F0), 1u));
    v51 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  _m_psllwi(_m_pmulhw((__m64)qword_CC6F0, (__m64)qword_CC7C0), 1u),
                  _m_psllwi(_m_pmulhw((__m64)qword_CC700, (__m64)qword_CC7B8), 1u)),
                _m_psllwi(_m_pmulhw((__m64)qword_CC710, (__m64)qword_CC7F8), 1u)),
              _m_psllwi(_m_pmulhw((__m64)qword_CC720, (__m64)qword_CC808), 1u)),
            _m_psllwi(_m_pmulhw((__m64)qword_CC730, (__m64)qword_CC7F0), 1u));
    v52.m64_u64 = qword_CC810;
    v53 = _m_punpcklwd(v52, v52);
    v54 = _m_punpckhwd(v52, v52);
    *(__m64 *)v4 = _m_psllwi(_m_pmulhw(_m_punpcklwd(v51, v50), v53), 1u);
    *(__m64 *)(v4 + 8) = _m_psllwi(_m_pmulhw(_m_punpckhwd(v51, v50), v54), 1u);
    v55 = _m_paddsw(_m_psllwi(_m_pmulhw(v54, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v56 = _m_paddsw(_m_psllwi(_m_pmulhw(v55, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v57 = _m_por(_m_psrlqi(v55, 0x10u), v56);
    v58 = _m_paddsw(_m_psllwi(_m_pmulhw(v56, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    qword_CC810 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v57, 0x10u), v58), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v58, (__m64)qword_CC740), 1u), (__m64)qword_CC748));
    v4 += 16;
    a2 -= 4;
    v5 += 4;
  }
  dword_CC83C = v5 & 0x7FFC;
  _m_empty();
}

