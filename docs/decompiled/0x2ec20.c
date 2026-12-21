// sub_2EC20 @ 0x2ec20 size 0x790
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __cdecl sub_2EC20(__m64 *a1, int a2)
{
  int v3; // edi
  __m64 *v4; // esi
  __int16 v5; // cx
  __m64 v6; // mm0
  __m64 v7; // mm1
  __m64 v8; // mm1
  __m64 v9; // mm0
  __m64 v10; // mm4
  __m64 v11; // mm4
  __m64 v12; // mm5
  __m64 v13; // mm6
  __m64 v14; // mm0
  __m64 v15; // mm7
  __m64 v16; // mm0
  __m64 v17; // mm0
  __m64 v18; // mm7
  __m64 v19; // mm0
  __m64 v20; // mm1
  __m64 v21; // mm0
  __m64 v22; // mm0
  __m64 v23; // mm7
  __m64 v24; // mm6
  __m64 v25; // mm7
  __m64 v26; // mm0
  __m64 v27; // mm1
  __m64 v28; // mm0
  __m64 v29; // mm0
  __m64 v30; // mm1
  __m64 v31; // mm0
  __m64 v32; // mm2
  __m64 v33; // mm0
  __m64 v34; // mm0
  __m64 v35; // mm1
  __m64 v36; // mm0
  __m64 v37; // mm2
  __m64 v38; // mm4
  __m64 v39; // mm1
  __m64 v40; // mm0
  __m64 v41; // mm1
  __m64 v42; // mm2
  __m64 v43; // mm0
  __m64 v44; // mm4
  __m64 v45; // mm1
  __m64 v46; // mm0
  __m64 v47; // mm1
  __m64 v48; // mm2
  __m64 v49; // mm0
  __m64 v50; // mm1
  __m64 v51; // mm6
  __m64 v52; // mm2
  __m64 v53; // mm3
  __m64 v54; // mm2
  __m64 v55; // mm6
  __m64 v56; // mm2
  __m64 v57; // mm3
  __m64 v58; // mm2
  __m64 v59; // mm6
  __m64 v60; // mm2
  __m64 v61; // mm3
  __m64 v62; // mm2
  __m64 v63; // mm6
  __m64 v64; // mm2
  __m64 v65; // mm3
  __m64 v66; // mm2
  __m64 v67; // mm7
  __m64 v68; // mm0
  __m64 v69; // mm7
  __m64 v70; // mm4
  __m64 v71; // mm1
  __m64 v72; // mm0
  __m64 v73; // mm1
  __m64 v74; // mm2
  __m64 v75; // mm0
  __m64 v76; // mm6
  __m64 v77; // mm4
  __m64 v78; // mm0
  __m64 v79; // mm1
  __m64 v80; // mm2
  __m64 v81; // mm0
  __m64 v82; // mm2
  __m64 v83; // mm4
  __m64 v84; // mm2
  __m64 v85; // mm3
  __m64 v86; // mm2
  __m64 v87; // mm7
  __m64 v88; // mm6
  __m64 v89; // mm1
  __m64 v90; // mm0
  __m64 v91; // mm7
  __m64 v92; // mm6
  __m64 v93; // mm1
  __m64 v94; // mm0
  __m64 v95; // mm1
  __m64 v96; // mm0
  __m64 v97; // mm1
  __m64 v98; // mm0
  __m64 v99; // mm1

  v3 = dword_CBBA0;
  v4 = a1 + 3072;
  v5 = dword_CC81C;
  while ( a2 > 0 )
  {
    v6 = _m_psradi(_m_pmaddwd((__m64)v4->m64_u64, (__m64)qword_CC590), 9u);
    v7 = _m_psradi(_m_pmaddwd(v4[1], (__m64)qword_CC590), 9u);
    v8 = _m_packssdw(v7, v7);
    v9 = _m_punpckldq(_m_packssdw(v6, v6), v8);
    v10 = _m_por(_mm_cvtsi32_si64(dword_CC7C8), _m_psllqi(v9, 0x10u));
    dword_CC7C8 = _mm_cvtsi64_si32(_m_psrlqi(v8, 0x30u));
    v11 = _m_pmaddwd(v10, (__m64)qword_CC598);
    v12 = _m_pmaddwd(v9, (__m64)qword_CC598);
    v13 = _mm_cvtsi32_si64(dword_CC7CC);
    v14 = _m_psradi(_m_paddd(_m_pmaddwd(v13, (__m64)qword_CC5A0), v11), 9u);
    v15 = _m_packssdw(v14, v14);
    v16 = _m_psradi(_m_paddd(_m_pmaddwd(v15, (__m64)qword_CC5A0), v12), 9u);
    v17 = _m_packssdw(v16, v16);
    v18 = _m_punpcklwd(v15, v17);
    v19 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v17, (__m64)qword_CC5A0), v11), 9u), 0x20u);
    v20 = _m_packssdw(v19, v19);
    v21 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v20, (__m64)qword_CC5A0), v12), 9u), 0x20u);
    v22 = _m_packssdw(v21, v21);
    v23 = _m_punpckldq(v18, _m_punpcklwd(v20, v22));
    dword_CC7CC = _mm_cvtsi64_si32(_m_pand(_m_paddsw(v22, _m_psrlwi(v22, 0xFu)), (__m64)0xFFFF0000FFFFLL));
    v24 = _m_pmaddwd(_m_por(v13, _m_psllqi(v23, 0x10u)), (__m64)qword_CC5A8);
    v25 = _m_pmaddwd(v23, (__m64)qword_CC5A8);
    v26 = _m_psradi(_m_paddd(_m_pmaddwd(_mm_cvtsi32_si64(qword_CC7D0), (__m64)qword_CC5B0), v24), 9u);
    v27 = _m_packssdw(v26, v26);
    v28 = _m_psradi(_m_paddd(_m_pmaddwd(v27, (__m64)qword_CC5B0), v25), 9u);
    v29 = _m_packssdw(v28, v28);
    v30 = _m_punpcklwd(v27, v29);
    v31 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v29, (__m64)qword_CC5B0), v24), 9u), 0x20u);
    v32 = _m_packssdw(v31, v31);
    v33 = _m_psrlqi(_m_psradi(_m_paddd(_m_pmaddwd(v32, (__m64)qword_CC5B0), v25), 9u), 0x20u);
    v34 = _m_packssdw(v33, v33);
    v35 = _m_punpckldq(v30, _m_punpcklwd(v32, v34));
    LODWORD(qword_CC7D0) = _mm_cvtsi64_si32(_m_pand(_m_paddsw(v34, _m_psrlwi(v34, 0xFu)), (__m64)0xFFFF0000FFFFLL));
    v36 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF48) & 0x7FFC));
    v37 = _m_paddsw(
            _m_packssdw(
              _m_psradi(_m_pmaddwd(_m_punpcklwd(v36, v36), (__m64)qword_CC5B8), 9u),
              _m_psradi(_m_pmaddwd(_m_punpckhwd(v36, v36), (__m64)qword_CC5B8), 9u)),
            v35);
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF54) & 0x7FFC)) = _m_paddsw(v37, _m_psrlwi(v37, 0xFu));
    v38 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF4C) & 0x7FFC));
    v39 = v36;
    v40 = _m_punpcklwd(v36, v38);
    v41 = _m_punpckhwd(v39, v38);
    v42 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v40, (__m64)qword_CC5C0), 9u),
            _m_psradi(_m_pmaddwd(v41, (__m64)qword_CC5C0), 9u));
    v43 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v40, (__m64)qword_CC5C8), 9u),
            _m_psradi(_m_pmaddwd(v41, (__m64)qword_CC5C8), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF58) & 0x7FFC)) = _m_paddsw(v42, _m_psrlwi(v42, 0xFu));
    v44 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF50) & 0x7FFC));
    v45 = v43;
    v46 = _m_punpcklwd(v43, v44);
    v47 = _m_punpckhwd(v45, v44);
    v48 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v46, (__m64)qword_CC5D0), 9u),
            _m_psradi(_m_pmaddwd(v47, (__m64)qword_CC5D0), 9u));
    v49 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v46, (__m64)qword_CC5D8), 9u),
            _m_psradi(_m_pmaddwd(v47, (__m64)qword_CC5D8), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF5C) & 0x7FFC)) = _m_paddsw(v48, _m_psrlwi(v48, 0xFu));
    v50 = _m_psrlqi(v49, 0x10u);
    v51 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF88) & 0x7FFC));
    v52 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v49, (__m64)qword_CC5E8),
              _m_pmaddwd(_m_por(_m_psllqi(v51, 0x10u), (__m64)qword_CC7A8), (__m64)qword_CC5E0)),
            9u);
    v53 = _m_psradi(_m_paddd(_m_pmaddwd(v50, (__m64)qword_CC5E8), _m_pmaddwd(v51, (__m64)qword_CC5E0)), 9u);
    v54 = _m_punpcklwd(_m_packssdw(v52, v52), _m_packssdw(v53, v53));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF98) & 0x7FFC)) = _m_paddsw(v54, _m_psrlwi(v54, 0xFu));
    qword_CC7A8 = (__int64)_m_psrlqi(v51, 0x30u);
    v55 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF8C) & 0x7FFC));
    v56 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v49, (__m64)qword_CC5F8),
              _m_pmaddwd(_m_por(_m_psllqi(v55, 0x10u), (__m64)qword_CC7B0), (__m64)qword_CC5F0)),
            9u);
    v57 = _m_psradi(_m_paddd(_m_pmaddwd(v50, (__m64)qword_CC5F8), _m_pmaddwd(v55, (__m64)qword_CC5F0)), 9u);
    v58 = _m_punpcklwd(_m_packssdw(v56, v56), _m_packssdw(v57, v57));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBFA0) & 0x7FFC)) = _m_paddsw(v58, _m_psrlwi(v58, 0xFu));
    qword_CC7B0 = (__int64)_m_psrlqi(v55, 0x30u);
    v59 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF9C) & 0x7FFC));
    v60 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v49, (__m64)qword_CC608),
              _m_pmaddwd(_m_por(_m_psllqi(v59, 0x10u), (__m64)qword_CC7B8), (__m64)qword_CC600)),
            9u);
    v61 = _m_psradi(_m_paddd(_m_pmaddwd(v50, (__m64)qword_CC608), _m_pmaddwd(v59, (__m64)qword_CC600)), 9u);
    v62 = _m_punpcklwd(_m_packssdw(v60, v60), _m_packssdw(v61, v61));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBFAC) & 0x7FFC)) = _m_paddsw(v62, _m_psrlwi(v62, 0xFu));
    qword_CC7B8 = (__int64)_m_psrlqi(v59, 0x30u);
    v63 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBFA4) & 0x7FFC));
    v64 = _m_psradi(
            _m_paddd(
              _m_pmaddwd(v49, (__m64)qword_CC618),
              _m_pmaddwd(_m_por(_m_psllqi(v63, 0x10u), (__m64)qword_CC7C0), (__m64)qword_CC610)),
            9u);
    v65 = _m_psradi(_m_paddd(_m_pmaddwd(v50, (__m64)qword_CC618), _m_pmaddwd(v63, (__m64)qword_CC610)), 9u);
    v66 = _m_punpcklwd(_m_packssdw(v64, v64), _m_packssdw(v65, v65));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBFB0) & 0x7FFC)) = _m_paddsw(v66, _m_psrlwi(v66, 0xFu));
    qword_CC7C0 = (__int64)_m_psrlqi(v63, 0x30u);
    v67 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF60) & 0x7FFC));
    v68 = _m_pmulhw(v67, unk_CC620);
    v69 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(
                  _m_pmulhw(v67, *(__m64 *)((char *)&dword_CC626 + 2)),
                  _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF74) & 0x7FFC)), (__m64)qword_CC638)),
                _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF78) & 0x7FFC)), (__m64)qword_CC648)),
              _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF7C) & 0x7FFC)), (__m64)qword_CC658)),
            _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF80) & 0x7FFC)), (__m64)qword_CC668));
    v70 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF94) & 0x7FFC));
    v71 = _m_paddsw(
            _m_paddsw(
              _m_paddsw(
                _m_paddsw(v68, _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF64) & 0x7FFC)), (__m64)qword_CC630)),
                _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF68) & 0x7FFC)), (__m64)qword_CC640)),
              _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF6C) & 0x7FFC)), (__m64)qword_CC650)),
            _m_pmulhw(*(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF70) & 0x7FFC)), (__m64)qword_CC660));
    v72 = _m_punpcklwd(v71, v70);
    v73 = _m_punpckhwd(v71, v70);
    v74 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v72, (__m64)qword_CC670), 9u),
            _m_psradi(_m_pmaddwd(v73, (__m64)qword_CC670), 9u));
    v75 = _m_packssdw(_m_psradi(_m_pmaddwd(v72, unk_CC678), 9u), _m_psradi(_m_pmaddwd(v73, unk_CC678), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBFA8) & 0x7FFC)) = _m_paddsw(v74, _m_psrlwi(v74, 0xFu));
    v76 = v75;
    v77 = *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF84) & 0x7FFC));
    v78 = _m_punpcklwd(v69, v77);
    v79 = _m_punpckhwd(v69, v77);
    v80 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v78, *(__m64 *)((char *)&dword_CC67E + 2)), 9u),
            _m_psradi(_m_pmaddwd(v79, *(__m64 *)((char *)&dword_CC67E + 2)), 9u));
    v81 = _m_packssdw(
            _m_psradi(_m_pmaddwd(v78, (__m64)qword_CC688), 9u),
            _m_psradi(_m_pmaddwd(v79, (__m64)qword_CC688), 9u));
    *(__m64 *)(v3 + 2 * ((v5 + (_WORD)dword_CBF90) & 0x7FFC)) = _m_paddsw(v80, _m_psrlwi(v80, 0xFu));
    v82 = v4[1];
    v83 = _m_punpckhwd((__m64)v4->m64_u64, v82);
    v84 = _m_punpcklwd((__m64)v4->m64_u64, v82);
    v85 = _m_punpcklwd(v84, v83);
    v86 = _m_punpckhwd(v84, v83);
    v87 = _m_psradi(_m_pmaddwd(_m_punpckhwd(v76, v85), (__m64)qword_CC690), 9u);
    v88 = _m_psradi(_m_pmaddwd(_m_punpcklwd(v76, v85), (__m64)qword_CC690), 9u);
    v89 = _m_psradi(_m_pmaddwd(_m_punpckhwd(v81, v86), (__m64)qword_CC698), 9u);
    v90 = _m_psradi(_m_pmaddwd(_m_punpcklwd(v81, v86), (__m64)qword_CC698), 9u);
    v91 = _m_punpcklwd(_m_packssdw(v87, v87), _m_packssdw(v89, v89));
    v92 = _m_punpcklwd(_m_packssdw(v88, v88), _m_packssdw(v90, v90));
    v93.m64_u64 = qword_CC7A0;
    v94 = _m_punpcklwd(v93, v93);
    v95 = _m_punpckhwd(v93, v93);
    v4->m64_u64 = (unsigned __int64)_m_psllwi(_m_pmulhw(v92, v94), 1u);
    v4[1].m64_u64 = (unsigned __int64)_m_psllwi(_m_pmulhw(v91, v95), 1u);
    v96 = _m_paddsw(_m_psllwi(_m_pmulhw(v95, (__m64)qword_CC6A8), 1u), (__m64)qword_CC6A0);
    v97 = _m_paddsw(_m_psllwi(_m_pmulhw(v96, (__m64)qword_CC6A8), 1u), (__m64)qword_CC6A0);
    v98 = _m_por(_m_psrlqi(v96, 0x10u), v97);
    v99 = _m_paddsw(_m_psllwi(_m_pmulhw(v97, (__m64)qword_CC6A8), 1u), (__m64)qword_CC6A0);
    qword_CC7A0 = (__int64)_m_por(
                             _m_psrlqi(_m_por(_m_psrlqi(v98, 0x10u), v99), 0x10u),
                             _m_paddsw(_m_psllwi(_m_pmulhw(v99, (__m64)qword_CC6A8), 1u), (__m64)qword_CC6A0));
    v4 += 2;
    v5 -= 4;
    a2 -= 4;
  }
  dword_CC81C = v5 & 0x7FFC;
  _m_empty();
}

