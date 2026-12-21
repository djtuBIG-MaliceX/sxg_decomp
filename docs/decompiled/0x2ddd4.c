// sub_2DDD4 @ 0x2ddd4 size 0x48c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl __spoils<ecx> sub_2DDD4(int a1, int a2)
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
  __m64 v39; // mm0
  __m64 v40; // mm1
  __m64 v41; // mm2
  __m64 v42; // mm3
  __m64 v43; // mm3
  __m64 v44; // mm2
  __m64 v45; // mm3
  __m64 v46; // mm2
  __m64 v47; // mm3
  __m64 v48; // mm2
  int v49; // eax
  __m64 v50; // mm5
  __m64 v51; // mm5
  __m64 v52; // mm4
  __m64 v53; // mm5
  __m64 v54; // mm5
  int v55; // eax
  int v56; // eax
  __m64 v57; // mm5
  __m64 v58; // mm7
  int v59; // eax
  __m64 v60; // mm5
  __m64 v61; // mm5
  __m64 v62; // mm4
  __m64 v63; // mm5
  __m64 v64; // mm5
  int v65; // eax
  int v66; // eax
  __m64 v67; // mm5
  __m64 v68; // mm1
  __m64 v69; // mm7
  __m64 v70; // mm4
  __m64 v71; // mm0
  __m64 v72; // mm1
  __m64 v73; // mm0
  __m64 v74; // mm1

  v3 = (__m64 *)dword_CBBA0;
  v4 = a1 + 24576;
  v5 = dword_CC82C;
  while ( a2 > 0 )
  {
    v6 = *(__m64 *)(v4 + 8);
    v7 = _m_por(_mm_cvtsi32_si64(qword_CC7A8), _m_psllqi(*(__m64 *)v4, 0x20u));
    v8 = *(__m64 *)(v4 + 4);
    v9 = _m_punpcklwd(v7, *(__m64 *)v4);
    v10 = _m_punpcklwd(v8, v6);
    v11 = _m_pmaddwd(_m_punpckhwd(v7, *(__m64 *)v4), (__m64)qword_CC590);
    v12 = _m_pmaddwd(_m_punpckhwd(v8, v6), (__m64)qword_CC590);
    LODWORD(qword_CC7A8) = _mm_cvtsi64_si32(_m_psrlqi(v6, 0x20u));
    v13 = _mm_cvtsi32_si64(HIDWORD(qword_CC7A8));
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
    HIDWORD(qword_CC7A8) = _mm_cvtsi64_si32(_m_paddsw(v23, _m_psrlwi(v23, 0xFu)));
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
    v39 = _m_punpckldq(v33, v38);
    v40 = _m_punpckhdq(v33, v38);
    v41 = _m_paddd(_mm_cvtsi32_si64(HIDWORD(qword_CC7B0)), (__m64)qword_CC5B8);
    v42 = _m_punpcklwd(v41, v41);
    HIDWORD(qword_CC7B0) = _mm_cvtsi64_si32(v41);
    v43 = _m_psubw(_m_punpckhdq(v42, v42), (__m64)qword_CC5C0);
    v44 = _m_psrawi(v43, 0xFu);
    v45 = _m_psubsw(_m_pxor(v43, v44), v44);
    v46 = _m_pmulhw(v45, (__m64)qword_CC5C8);
    v47 = _m_psrlwi(_m_pmullw(v45, (__m64)qword_CC5C8), 1u);
    v48 = _m_paddw(v46, (__m64)qword_CC5D0);
    v49 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(v48)) & 0x7FFF;
    v50 = _m_punpcklwd(v47, v47);
    v51 = _m_punpckldq(v50, v50);
    v52 = _m_paddsw(
            _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v49), v51), 1u),
            _m_psllwi(
              _m_pmulhw(
                *(__m64 *)((char *)v3 + 2 * (((_WORD)v49 - 1) & 0x7FFF)),
                _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v51)),
              1u));
    v53 = _m_paddsw(_m_psllwi(_m_pmulhw(v52, (__m64)qword_CC5D8), 1u), v40);
    v54 = _m_paddsw(v53, _m_psllwi(_m_psrlwi(v53, 0xFu), 1u));
    v55 = (v5 + (_WORD)qword_CC630) & 0x7FFC;
    *(__m64 *)((char *)v3 + 2 * v55) = v54;
    if ( v55 == 0 )
      v3[0x2000].m64_u64 = (unsigned __int64)v54;
    v56 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v48, 0x20u))) & 0x7FFF;
    v57 = _m_punpckhdq(v47, v47);
    v58 = _m_paddsw(
            _m_paddsw(
              _m_psllwi(_m_pmulhw(v40, (__m64)qword_CC5E0), 1u),
              _m_psllwi(_m_pmulhw(v52, (__m64)qword_CC5E8), 1u)),
            _m_psllwi(
              _m_pmulhw(
                _m_paddsw(
                  _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v56), v57), 1u),
                  _m_psllwi(
                    _m_pmulhw(
                      *(__m64 *)((char *)v3 + 2 * (((_WORD)v56 - 1) & 0x7FFF)),
                      _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v57)),
                    1u)),
                (__m64)qword_CC5F0),
              1u));
    v59 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v48, 0x10u))) & 0x7FFF;
    v60 = _m_punpcklwd(v47, v47);
    v61 = _m_punpckhdq(v60, v60);
    v62 = _m_paddsw(
            _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v59), v61), 1u),
            _m_psllwi(
              _m_pmulhw(
                *(__m64 *)((char *)v3 + 2 * (((_WORD)v59 - 1) & 0x7FFF)),
                _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v61)),
              1u));
    v63 = _m_paddsw(
            _m_paddsw(_m_psllwi(_m_pmulhw(v62, (__m64)qword_CC5F8), 1u), v39),
            _m_psllwi(_m_pmulhw(v40, (__m64)qword_CC600), 1u));
    v64 = _m_paddsw(v63, _m_psllwi(_m_psrlwi(v63, 0xFu), 1u));
    v65 = (v5 + WORD2(qword_CC630)) & 0x7FFC;
    *(__m64 *)((char *)v3 + 2 * v65) = v64;
    if ( v65 == 0 )
      v3[0x2000].m64_u64 = (unsigned __int64)v64;
    v66 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v48, 0x30u))) & 0x7FFF;
    v67 = _m_punpckhdq(v47, v47);
    v68.m64_u64 = qword_CC7A0;
    v69 = _m_psllwi(_m_pmulhw(v58, (__m64)qword_CC7A0), 1u);
    v70 = _m_psllwi(
            _m_pmulhw(
              _m_paddsw(
                _m_paddsw(
                  _m_psllwi(_m_pmulhw(v39, (__m64)qword_CC608), 1u),
                  _m_psllwi(_m_pmulhw(v62, (__m64)qword_CC610), 1u)),
                _m_psllwi(
                  _m_pmulhw(
                    _m_paddsw(
                      _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v66), v67), 1u),
                      _m_psllwi(
                        _m_pmulhw(
                          *(__m64 *)((char *)v3 + 2 * (((_WORD)v66 - 1) & 0x7FFF)),
                          _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v67)),
                        1u)),
                    (__m64)qword_CC618),
                  1u)),
              (__m64)qword_CC7A0),
            1u);
    *(__m64 *)v4 = _m_punpcklwd(v70, v69);
    *(__m64 *)(v4 + 8) = _m_punpckhwd(v70, v69);
    v71 = _m_paddsw(_m_psllwi(_m_pmulhw(v68, *(__m64 *)((char *)&dword_CC626 + 2)), 1u), unk_CC620);
    v72 = _m_paddsw(_m_psllwi(_m_pmulhw(v71, *(__m64 *)((char *)&dword_CC626 + 2)), 1u), unk_CC620);
    v73 = _m_por(_m_psrlqi(v71, 0x10u), v72);
    v74 = _m_paddsw(_m_psllwi(_m_pmulhw(v72, *(__m64 *)((char *)&dword_CC626 + 2)), 1u), unk_CC620);
    qword_CC7A0 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v73, 0x10u), v74), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v74, *(__m64 *)((char *)&dword_CC626 + 2)), 1u), unk_CC620));
    v4 += 16;
    a2 -= 4;
    v5 += 4;
  }
  dword_CC82C = v5 & 0x7FFC;
  _m_empty();
}

