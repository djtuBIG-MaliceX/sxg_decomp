// sub_2B104 @ 0x2b104 size 0x71d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl sub_2B104(__m64 *a1, int a2)
{
  int v3; // edi
  __m64 *v4; // esi
  __int16 v5; // cx
  __m64 v6; // mm2
  __m64 v7; // mm1
  __m64 v8; // mm0
  __m64 v9; // mm4
  __m64 v10; // mm4
  __m64 v11; // mm5
  __m64 v12; // mm6
  __m64 v13; // mm0
  __m64 v14; // mm7
  __m64 v15; // mm0
  __m64 v16; // mm0
  __m64 v17; // mm7
  __m64 v18; // mm0
  __m64 v19; // mm1
  __m64 v20; // mm0
  __m64 v21; // mm0
  __m64 v22; // mm7
  __m64 v23; // mm6
  __m64 v24; // mm7
  __m64 v25; // mm0
  __m64 v26; // mm1
  __m64 v27; // mm0
  __m64 v28; // mm0
  __m64 v29; // mm1
  __m64 v30; // mm0
  __m64 v31; // mm2
  __m64 v32; // mm0
  __m64 v33; // mm0
  __m64 v34; // mm1
  __m64 v35; // mm0
  __m64 v36; // mm2
  __m64 v37; // mm4
  __m64 v38; // mm1
  __m64 v39; // mm0
  __m64 v40; // mm1
  __m64 v41; // mm2
  __m64 v42; // mm0
  __m64 v43; // mm4
  __m64 v44; // mm1
  __m64 v45; // mm0
  __m64 v46; // mm1
  __m64 v47; // mm2
  __m64 v48; // mm0
  __m64 v49; // mm1
  __m64 v50; // mm6
  __m64 v51; // mm2
  __m64 v52; // mm3
  __m64 v53; // mm2
  __m64 v54; // mm6
  __m64 v55; // mm2
  __m64 v56; // mm3
  __m64 v57; // mm2
  __m64 v58; // mm6
  __m64 v59; // mm2
  __m64 v60; // mm3
  __m64 v61; // mm2
  __m64 v62; // mm6
  __m64 v63; // mm2
  __m64 v64; // mm3
  __m64 v65; // mm2
  __m64 v66; // mm7
  __m64 v67; // mm0
  __m64 v68; // mm7
  __m64 v69; // mm4
  __m64 v70; // mm1
  __m64 v71; // mm0
  __m64 v72; // mm1
  __m64 v73; // mm2
  __m64 v74; // mm0
  __m64 v75; // mm6
  __m64 v76; // mm4
  __m64 v77; // mm0
  __m64 v78; // mm1
  __m64 v79; // mm2
  __m64 v80; // mm0
  __m64 v81; // mm7
  __m64 v82; // mm6
  __m64 v83; // mm7
  __m64 v84; // mm1
  __m64 v85; // mm0
  __m64 v86; // mm1
  __m64 v87; // mm0
  __m64 v88; // mm1
  __m64 v89; // mm0
  __m64 v90; // mm1

  v3 = dword_CBB98;
  v4 = a1 + 1024;
  v5 = dword_CC818;
  while ( a2 > 0 )
  {
    v6 = v4[1];
    v7 = _m_punpckhwd((__m64)v4->m64_u64, v6);
    v8 = _m_punpcklwd(_m_punpcklwd((__m64)v4->m64_u64, v6), v7);
    v9 = _m_por(_mm_cvtsi32_si64(dword_CC778), _m_psllqi(v8, 0x10u));
    dword_CC778 = _mm_cvtsi64_si32(_m_psrldi(v7, 0x10u));
    v10 = _m_pmaddwd(v9, (__m64)qword_CC3D0);
    v11 = _m_pmaddwd(v8, (__m64)qword_CC3D0);
    v12 = _mm_cvtsi32_si64(dword_CC77C);
    v13 = _m_psradi(_m_paddd(_m_pmaddwd(v12, (__m64)qword_CC3D8), v10), 9u);
    v14 = _m_packssdw(v13, v13);
    v15 = _m_psradi(_m_paddd(_m_pmaddwd(v14, (__m64)qword_CC3D8), v11), 9u);
    v16 = _m_packssdw(v15, v15);
    v17 = _m_punpcklwd(v14, v16);
    v18 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v16, (__m64)qword_CC3D8), v10), 9u), 0x20u);
    v19 = _m_packssdw(v18, v18);
    v20 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v19, (__m64)qword_CC3D8), v11), 9u), 0x20u);
    v21 = _m_packssdw(v20, v20);
    v22 = _m_punpckldq(v17, _m_punpcklwd(v19, v21));
    dword_CC77C = _mm_cvtsi64_si32(_m_pand(_m_paddsw(v21, _m_psrlwi(v21, 0xFu)), (__m64)0xFFFF0000FFFFLL));
    v23 = _m_pmaddwd(_m_por(v12, _m_psllqi(v22, 0x10u)), (__m64)qword_CC3E0);
    v24 = _m_pmaddwd(v22, (__m64)qword_CC3E0);
    v25 = _m_psradi(_m_paddd(_m_pmaddwd(_mm_cvtsi32_si64(dword_CC780), (__m64)qword_CC3E8), v23), 9u);
    v26 = _m_packssdw(v25, v25);
    v27 = _m_psradi(_m_paddd(_m_pmaddwd(v26, (__m64)qword_CC3E8), v24), 9u);
    v28 = _m_packssdw(v27, v27);
    v29 = _m_punpcklwd(v26, v28);
    v30 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v28, (__m64)qword_CC3E8), v23), 9u), 0x20u);
    v31 = _m_packssdw(v30, v30);
    v32 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v31, (__m64)qword_CC3E8), v24), 9u), 0x20u);
    v33 = _m_packssdw(v32, v32);
    v34 = _m_punpckldq(v29, _m_punpcklwd(v31, v33));
    dword_CC780 = _mm_cvtsi64_si32(_m_pand(_m_paddsw(v33, _m_psrlwi(v33, 0xFu)), (__m64)0xFFFF0000FFFFLL));
    v35 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBED8) & 0x7FFC));
    v36 = _m_paddsw(
            _m_packssdw(
              _m_psradi(_m_pmaddwd(_m_punpcklwd(v35, v35), (__m64)qword_CC3F0), 9u),
              _m_psradi(_m_pmaddwd(_m_punpckhwd(v35, v35), (__m64)qword_CC3F0), 9u)),
            v34);
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEFC) & 0x7FFC)) = _m_paddsw(v36, _m_psrlwi(v36, 0xFu));
    v37 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEE4) & 0x7FFC));
    v38 = v35;
    v39 = _m_punpcklwd(v35, v37);
    v40 = _m_punpckhwd(v38, v37);
    v41 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v39, (__m64)qword_CC3F8), 9u),
            _m_psradi(_m_pmaddwd(v40, (__m64)qword_CC3F8), 9u));
    v42 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v39, (__m64)qword_CC400), 9u),
            _m_psradi(_m_pmaddwd(v40, (__m64)qword_CC400), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEF8) & 0x7FFC)) = _m_paddsw(v41, _m_psrlwi(v41, 0xFu));
    v43 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEEC) & 0x7FFC));
    v44 = v42;
    v45 = _m_punpcklwd(v42, v43);
    v46 = _m_punpckhwd(v44, v43);
    v47 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v45, (__m64)qword_CC408), 9u),
            _m_psradi(_m_pmaddwd(v46, (__m64)qword_CC408), 9u));
    v48 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v45, (__m64)qword_CC410), 9u),
            _m_psradi(_m_pmaddwd(v46, (__m64)qword_CC410), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF0C) & 0x7FFC)) = _m_paddsw(v47, _m_psrlwi(v47, 0xFu));
    v49 = _m_psrlqi(v48, 0x10u);
    v50 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEE8) & 0x7FFC));
    v51 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v48, (__m64)qword_CC420),
              _m_pmaddwd(_m_por(_m_psllqi(v50, 0x10u), (__m64)qword_CC758), (__m64)qword_CC418)),
            9u);
    v52 = _m_psradi(_m_paddd(_m_pmaddwd(v49, (__m64)qword_CC420), _m_pmaddwd(v50, (__m64)qword_CC418)), 9u);
    v53 = _m_punpcklwd(_m_packssdw(v51, v51), _m_packssdw(v52, v52));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF34) & 0x7FFC)) = _m_paddsw(v53, _m_psrlwi(v53, 0xFu));
    qword_CC758 = (__int64)_m_psrlqi(v50, 0x30u);
    v54 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF28) & 0x7FFC));
    v55 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v48, (__m64)qword_CC430),
              _m_pmaddwd(_m_por(_m_psllqi(v54, 0x10u), (__m64)qword_CC760), (__m64)qword_CC428)),
            9u);
    v56 = _m_psradi(_m_paddd(_m_pmaddwd(v49, (__m64)qword_CC430), _m_pmaddwd(v54, (__m64)qword_CC428)), 9u);
    v57 = _m_punpcklwd(_m_packssdw(v55, v55), _m_packssdw(v56, v56));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF3C) & 0x7FFC)) = _m_paddsw(v57, _m_psrlwi(v57, 0xFu));
    qword_CC760 = (__int64)_m_psrlqi(v54, 0x30u);
    v58 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF30) & 0x7FFC));
    v59 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v48, (__m64)qword_CC440),
              _m_pmaddwd(_m_por(_m_psllqi(v58, 0x10u), (__m64)qword_CC768), (__m64)qword_CC438)),
            9u);
    v60 = _m_psradi(_m_paddd(_m_pmaddwd(v49, (__m64)qword_CC440), _m_pmaddwd(v58, (__m64)qword_CC438)), 9u);
    v61 = _m_punpcklwd(_m_packssdw(v59, v59), _m_packssdw(v60, v60));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF40) & 0x7FFC)) = _m_paddsw(v61, _m_psrlwi(v61, 0xFu));
    qword_CC768 = (__int64)_m_psrlqi(v58, 0x30u);
    v62 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF38) & 0x7FFC));
    v63 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v48, (__m64)qword_CC450),
              _m_pmaddwd(_m_por(_m_psllqi(v62, 0x10u), (__m64)qword_CC770), (__m64)qword_CC448)),
            9u);
    v64 = _m_psradi(_m_paddd(_m_pmaddwd(v49, (__m64)qword_CC450), _m_pmaddwd(v62, (__m64)qword_CC448)), 9u);
    v65 = _m_punpcklwd(_m_packssdw(v63, v63), _m_packssdw(v64, v64));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF44) & 0x7FFC)) = _m_paddsw(v65, _m_psrlwi(v65, 0xFu));
    qword_CC770 = (__int64)_m_psrlqi(v62, 0x30u);
    v66 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBFB4) & 0x7FFC));
    v67 = _m_pmulhw(v66, (__m64)qword_CC458);
    v68 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  _m_pmulhw(v66, (__m64)qword_CC460),
                  _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEC8) & 0x7FFC)), (__m64)qword_CC470)),
                _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBECC) & 0x7FFC)), (__m64)qword_CC480)),
              _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBED0) & 0x7FFC)), (__m64)qword_CC490)),
            _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBED4) & 0x7FFC)), (__m64)qword_CC4A0));
    v69 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF00) & 0x7FFC));
    v70 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  v67,
                  _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + LOWORD(dword_CBEB8[0])) & 0x7FFC)), (__m64)qword_CC468)),
                _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEBC) & 0x7FFC)), (__m64)qword_CC478)),
              _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEC0) & 0x7FFC)), (__m64)qword_CC488)),
            _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBEC4) & 0x7FFC)), (__m64)qword_CC498));
    v71 = _m_punpcklwd(v70, v69);
    v72 = _m_punpckhwd(v70, v69);
    v73 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v71, (__m64)qword_CC4A8), 9u),
            _m_psradi(_m_pmaddwd(v72, (__m64)qword_CC4A8), 9u));
    v74 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v71, (__m64)qword_CC4B0), 9u),
            _m_psradi(_m_pmaddwd(v72, (__m64)qword_CC4B0), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF18) & 0x7FFC)) = _m_paddsw(v73, _m_psrlwi(v73, 0xFu));
    v75 = v74;
    v76 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF14) & 0x7FFC));
    v77 = _m_punpcklwd(v68, v76);
    v78 = _m_punpckhwd(v68, v76);
    v79 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v77, (__m64)qword_CC4B8), 9u),
            _m_psradi(_m_pmaddwd(v78, (__m64)qword_CC4B8), 9u));
    v80 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v77, (__m64)qword_CC4C0), 9u),
            _m_psradi(_m_pmaddwd(v78, (__m64)qword_CC4C0), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF2C) & 0x7FFC)) = _m_paddsw(v79, _m_psrlwi(v79, 0xFu));
    v81 = v75;
    v82 = _m_punpcklwd(v75, v80);
    v83 = _m_punpckhwd(v81, v80);
    v84.m64_u64 = qword_CC750;
    v85 = _m_punpcklwd(v84, v84);
    v86 = _m_punpckhwd(v84, v84);
    v4->m64_u64 = (unsigned __int64)_m_psllwi(_m_pmulhw(v82, v85), 1u);
    v4[1].m64_u64 = (unsigned __int64)_m_psllwi(_m_pmulhw(v83, v86), 1u);
    v87 = _m_paddsw(_m_psllwi(_m_pmulhw(v86, (__m64)qword_CC4E0), 1u), (__m64)qword_CC4D8);
    v88 = _m_paddsw(_m_psllwi(_m_pmulhw(v87, (__m64)qword_CC4E0), 1u), (__m64)qword_CC4D8);
    v89 = _m_por(_m_psrlqi(v87, 0x10u), v88);
    v90 = _m_paddsw(_m_psllwi(_m_pmulhw(v88, (__m64)qword_CC4E0), 1u), (__m64)qword_CC4D8);
    qword_CC750 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v89, 0x10u), v90), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v90, (__m64)qword_CC4E0), 1u), (__m64)qword_CC4D8));
    v4 += 2;
    v5 -= 4;
    a2 -= 4;
  }
  dword_CC818 = v5 & 0x7FFC;
  _m_empty();
}

