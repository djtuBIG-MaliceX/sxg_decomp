// sub_2D684 @ 0x2d684 size 0x74d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl __spoils<ecx> sub_2D684(int a1, int a2)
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
  __m64 v40; // mm3
  __m64 v41; // mm3
  __m64 v42; // mm4
  __m64 v43; // mm3
  __m64 v44; // mm4
  __m64 v45; // mm0
  __m64 v46; // mm3
  __m64 v47; // mm0
  __m64 v48; // mm7
  __m64 v49; // mm3
  __m64 v50; // mm5
  __m64 v51; // mm6
  __m64 v52; // mm1
  __m64 v53; // mm2
  __m64 v54; // mm5
  __m64 v55; // mm6
  __m64 v56; // mm1
  __m64 v57; // mm2
  __m64 v58; // mm1
  __m64 v59; // mm2
  __m64 v60; // mm5
  __m64 v61; // mm6
  __m64 v62; // mm5
  __m64 v63; // mm6
  __m64 v64; // mm5
  __m64 v65; // mm6
  __m64 v66; // mm4
  __m64 v67; // mm5
  __m64 v68; // mm2
  __m64 v69; // mm5
  __m64 v70; // mm2
  __m64 v71; // mm4
  __m64 v72; // mm6
  __m64 v73; // mm2
  __m64 v74; // mm4
  __m64 v75; // mm3
  __m64 v76; // mm2
  int v77; // eax
  __m64 v78; // mm5
  __m64 v79; // mm5
  __m64 v80; // mm4
  int v81; // eax
  __m64 v82; // mm5
  __m64 v83; // mm5
  int v84; // eax
  __m64 v85; // mm5
  __m64 v86; // mm5
  __m64 v87; // mm4
  int v88; // eax
  __m64 v89; // mm5
  __m64 v90; // mm5
  __m64 v91; // mm4
  __m64 v92; // mm5
  int v93; // eax
  __m64 v94; // mm5
  int v95; // eax
  __m64 v96; // mm1
  __m64 v97; // mm4
  __m64 v98; // mm7
  __m64 v99; // mm6
  __m64 v100; // mm7
  __m64 v101; // mm0
  __m64 v102; // mm7
  __m64 v103; // mm0
  __m64 v104; // mm7

  v3 = (__m64 *)dword_CBBA0;
  v4 = a1 + 24576;
  v5 = dword_CC830;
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
    v39 = _m_paddd(_mm_cvtsi32_si64(dword_CC7C8), (__m64)qword_CC5B8);
    dword_CC7C8 = _mm_cvtsi64_si32(v39);
    v40 = _m_punpcklwd(v39, v39);
    v41 = _m_punpckhdq(v40, v40);
    v42 = _m_psllwi(_m_pmulhw(_m_psllwi(_m_pmulhw(v41, (__m64)qword_CC5C0), 3u), (__m64)qword_CC5C8), 3u);
    v43 = _m_psubw(v41, (__m64)qword_CC5D0);
    v44 = _m_psubw(v42, (__m64)qword_CC5D8);
    v45 = _m_psrawi(v43, 0xFu);
    v46 = _m_psubsw(_m_pxor(v43, v45), v45);
    v47 = _m_psrawi(v44, 0xFu);
    v48 = _m_psubsw(_m_pxor(v44, v47), v47);
    v49 = _m_psubsw(v46, (__m64)qword_CC5E0);
    v50 = _m_psradi(_m_pmaddwd(_m_punpcklwd(v49, v49), (__m64)qword_CC5F0), 7u);
    v51 = _m_psradi(_m_pmaddwd(_m_punpckhdq(v49, _m_psubsw(v48, (__m64)qword_CC5E8)), (__m64)qword_CC5F8), 7u);
    v52 = _m_psradi(_m_pmaddwd(_m_psradi((__m64)qword_CC7D0, 8u), unk_CC620), 7u);
    v53 = _m_psradi(_m_pmaddwd(_m_psradi((__m64)qword_CC7D8, 8u), *(__m64 *)((char *)&dword_CC626 + 2)), 7u);
    v54 = _m_psubd(
            _m_paddd(
              _m_punpckldq(_m_psrad(v50, (__m64)qword_CC600), _m_psrad(_m_psrlqi(v50, 0x20u), (__m64)qword_CC610)),
              (__m64)qword_CC7D0),
            _m_punpckldq(_m_psrad(v52, (__m64)qword_CC630), _m_psrad(_m_psrlqi(v52, 0x20u), (__m64)qword_CC640)));
    v55 = _m_psubd(
            _m_paddd(
              _m_punpckldq(_m_psrad(v51, (__m64)qword_CC608), _m_psrad(_m_psrlqi(v51, 0x20u), (__m64)qword_CC618)),
              (__m64)qword_CC7D8),
            _m_punpckldq(_m_psrad(v53, (__m64)qword_CC638), _m_psrad(_m_psrlqi(v53, 0x20u), (__m64)qword_CC648)));
    v56 = _m_pcmpgtd(v54, (__m64)0x7FFFFF007FFFFFLL);
    v57 = _m_pcmpgtd(v55, (__m64)0x7FFFFF007FFFFFLL);
    v58 = _m_por(_m_pandn(v56, v54), _m_psrldi(v56, 9u));
    v59 = _m_por(_m_pandn(v57, v55), _m_psrldi(v57, 9u));
    v60 = _m_pcmpgtd((__m64)0xFF800000FF800000uLL, v58);
    v61 = _m_pcmpgtd((__m64)0xFF800000FF800000uLL, v59);
    qword_CC7D0 = (__int64)_m_por(_m_pandn(v60, v58), _m_pslldi(v60, 0x17u));
    qword_CC7D8 = (__int64)_m_por(_m_pandn(v61, v59), _m_pslldi(v61, 0x17u));
    v62 = _m_psradi(_m_psubd((__m64)qword_CC7D0, (__m64)qword_CC650), 6u);
    v63 = _m_psradi(_m_psubd((__m64)qword_CC7D8, (__m64)qword_CC658), 6u);
    v64 = _m_packssdw(v62, v62);
    v65 = _m_packssdw(v63, v63);
    v66 = _m_punpcklwd(v48, v64);
    v67 = _m_psllwi(_m_pmulhw(v64, (__m64)qword_CC660), 1u);
    v68 = _m_psllwi(_m_pmulhw(v65, (__m64)qword_CC668), 1u);
    v69 = _m_punpcklwd(v67, v67);
    v70 = _m_punpcklwd(v68, v68);
    qword_CC698 = (__int64)_m_punpckldq(v69, v69);
    qword_CC688 = (__int64)_m_punpckhdq(v69, v69);
    qword_CC6A8 = (__int64)_m_punpckldq(v70, v70);
    v71 = _m_pmaddwd(v66, (__m64)qword_CC670);
    v72 = _m_pmaddwd(_m_punpcklwd(_m_punpcklwd(v65, v65), _m_punpckhwd(v48, v48)), unk_CC678);
    v73 = _m_punpcklwd(v71, v72);
    v74 = _m_punpckhwd(v71, v72);
    v75 = _m_psrlwi(_m_punpcklwd(v73, v74), 1u);
    v76 = _m_paddw(_m_punpckhwd(v73, v74), *(__m64 *)((char *)&dword_CC67E + 2));
    v77 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v76, 0x10u))) & 0x7FFF;
    v78 = _m_punpcklwd(v75, v75);
    v79 = _m_punpckhdq(v78, v78);
    v80 = _m_paddsw(
            _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v77), v79), 1u),
            _m_psllwi(
              _m_pmulhw(
                *(__m64 *)((char *)v3 + 2 * (((_WORD)v77 - 1) & 0x7FFF)),
                _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v79)),
              1u));
    qword_CC7E0 = (__int64)_m_paddsw(v80, _m_psllwi(_m_pmulhw(v80, (__m64)qword_CC688), 1u));
    qword_CC7E8 = qword_CC7E0;
    v81 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v76, 0x30u))) & 0x7FFF;
    v82 = _m_punpckhwd(v75, v75);
    v83 = _m_punpckhdq(v82, v82);
    qword_CC7F0 = (__int64)_m_paddsw(
                             _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v81), v83), 1u),
                             _m_psllwi(
                               _m_pmulhw(
                                 *(__m64 *)((char *)v3 + 2 * (((_WORD)v81 - 1) & 0x7FFF)),
                                 _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v83)),
                               1u));
    v84 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(v76)) & 0x7FFF;
    v85 = _m_punpcklwd(v75, v75);
    v86 = _m_punpckldq(v85, v85);
    v87 = _m_paddsw(
            _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v84), v86), 1u),
            _m_psllwi(
              _m_pmulhw(
                *(__m64 *)((char *)v3 + 2 * (((_WORD)v84 - 1) & 0x7FFF)),
                _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v86)),
              1u));
    qword_CC7F8 = (__int64)_m_paddsw(v87, _m_psllwi(_m_pmulhw(v87, (__m64)qword_CC698), 1u));
    qword_CC800 = qword_CC7F8;
    v88 = (v5 + (unsigned __int16)_mm_cvtsi64_si32(_m_psrlqi(v76, 0x20u))) & 0x7FFF;
    v89 = _m_punpckhwd(v75, v75);
    v90 = _m_punpckldq(v89, v89);
    v91 = _m_paddsw(
            _m_psllwi(_m_pmulhw(*(__m64 *)((char *)v3 + 2 * v88), v90), 1u),
            _m_psllwi(
              _m_pmulhw(
                *(__m64 *)((char *)v3 + 2 * (((_WORD)v88 - 1) & 0x7FFF)),
                _m_psubw((__m64)0x7FFF7FFF7FFF7FFFLL, v90)),
              1u));
    qword_CC808 = (__int64)_m_paddsw(v91, _m_psllwi(_m_pmulhw(v91, (__m64)qword_CC6A8), 1u));
    v92 = _m_psllwi(_m_pmulhw((__m64)qword_CC7C0, (__m64)qword_CC6B0), 1u);
    v93 = (v5 + (_WORD)dword_CC6C8) & 0x7FFC;
    *(__m64 *)((char *)v3 + 2 * v93) = v92;
    if ( v93 == 0 )
      v3[0x2000].m64_u64 = (unsigned __int64)v92;
    v94 = _m_paddsw(_m_psllwi(_m_pmulhw((__m64)qword_CC7C0, (__m64)qword_CC6D0), 1u), (__m64)qword_CC7B8);
    v95 = (v5 + (_WORD)dword_CC6E8) & 0x7FFC;
    *(__m64 *)((char *)v3 + 2 * v95) = v94;
    if ( v95 == 0 )
      v3[0x2000].m64_u64 = (unsigned __int64)v94;
    v96 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  _m_psllwi(_m_pmulhw((__m64)qword_CC6F8, (__m64)qword_CC7C0), 1u),
                  _m_psllwi(_m_pmulhw((__m64)qword_CC708, (__m64)qword_CC7B8), 1u)),
                _m_psllwi(_m_pmulhw((__m64)qword_CC718, (__m64)qword_CC7E0), 1u)),
              _m_psllwi(_m_pmulhw((__m64)qword_CC728, (__m64)qword_CC808), 1u)),
            _m_psllwi(_m_pmulhw((__m64)qword_CC738, (__m64)qword_CC7F0), 1u));
    v97 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  _m_psllwi(_m_pmulhw((__m64)qword_CC6F0, (__m64)qword_CC7C0), 1u),
                  _m_psllwi(_m_pmulhw((__m64)qword_CC700, (__m64)qword_CC7B8), 1u)),
                _m_psllwi(_m_pmulhw((__m64)qword_CC710, (__m64)qword_CC7F8), 1u)),
              _m_psllwi(_m_pmulhw((__m64)qword_CC720, (__m64)qword_CC808), 1u)),
            _m_psllwi(_m_pmulhw((__m64)qword_CC730, (__m64)qword_CC7F0), 1u));
    v98.m64_u64 = qword_CC810;
    v99 = _m_punpcklwd(v98, v98);
    v100 = _m_punpckhwd(v98, v98);
    *(__m64 *)v4 = _m_psllwi(_m_pmulhw(_m_punpcklwd(v97, v96), v99), 1u);
    *(__m64 *)(v4 + 8) = _m_psllwi(_m_pmulhw(_m_punpckhwd(v97, v96), v100), 1u);
    v101 = _m_paddsw(_m_psllwi(_m_pmulhw(v100, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v102 = _m_paddsw(_m_psllwi(_m_pmulhw(v101, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    v103 = _m_por(_m_psrlqi(v101, 0x10u), v102);
    v104 = _m_paddsw(_m_psllwi(_m_pmulhw(v102, (__m64)qword_CC740), 1u), (__m64)qword_CC748);
    qword_CC810 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v103, 0x10u), v104), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v104, (__m64)qword_CC740), 1u), (__m64)qword_CC748));
    v4 += 16;
    a2 -= 4;
    v5 += 4;
  }
  dword_CC830 = v5 & 0x7FFC;
  _m_empty();
}

