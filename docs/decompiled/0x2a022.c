// sub_2A022 @ 0x2a022 size 0x72b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_2A022@<eax>(int a1@<eax>)
{
  __m64 *v2; // edx
  __m64 v3; // mm7
  __m64 v4; // mm4
  __m64 v5; // mm5
  __m64 *v6; // esi
  int i; // ebx
  int v8; // ecx
  __m64 v9; // mm6
  __m64 v10; // mm0
  __m64 v11; // mm7
  __m64 v12; // mm0
  __m64 v13; // mm0
  __m64 v14; // mm2
  __m64 v15; // mm4
  __m64 v16; // mm3
  __m64 v17; // mm2
  __m64 v18; // mm7
  __m64 v19; // mm2
  __m64 v20; // mm2
  __m64 v21; // mm0
  __m64 v22; // mm4
  __m64 v23; // mm1
  __m64 v24; // mm0
  __m64 v25; // mm7
  __m64 v26; // mm0
  __m64 v27; // mm0
  __m64 v28; // mm2
  __m64 v29; // mm4
  __m64 v30; // mm3
  __m64 v31; // mm2
  __m64 v32; // mm2
  __m64 *v33; // esi
  unsigned int *v34; // edi
  __m64 v35; // mm6
  __m64 v36; // mm7
  int j; // ebx
  int v38; // ecx
  __m64 v39; // mm0
  __m64 v40; // mm1
  __m64 v41; // mm2
  __m64 v42; // mm3
  __m64 v43; // mm0
  __m64 v44; // mm1
  __m64 v45; // mm2
  __m64 v46; // mm3
  __m64 v47; // mm1
  __m64 v48; // mm2
  __m64 v49; // mm3
  __m64 v50; // mm0
  __m64 v51; // mm1
  __m64 v52; // mm3
  __m64 v53; // mm2
  __m64 v54; // mm0
  __m64 v55; // mm1
  __m64 v56; // mm2
  __m64 v57; // mm3
  int result; // eax
  __m64 *v59; // esi
  unsigned int *v60; // edi
  __m64 v61; // mm6
  int k; // ebx
  int v63; // ecx
  __m64 v64; // mm7
  __m64 v65; // mm0
  __m64 v66; // mm1
  __m64 v67; // mm2
  __m64 v68; // mm3
  __m64 v69; // mm0
  __m64 v70; // mm1
  __m64 v71; // mm0
  __m64 v72; // mm1
  __m64 v73; // mm1
  __m64 v74; // mm2
  __m64 v75; // mm3
  __m64 v76; // mm2
  __m64 v77; // mm3
  __m64 v78; // mm3
  __m64 *v79; // esi
  unsigned int *v80; // edi
  __m64 v81; // mm6
  __m64 v82; // mm7
  int m; // ebx
  int v84; // ecx
  __m64 v85; // mm0
  __m64 v86; // mm1
  __m64 v87; // mm2
  __m64 v88; // mm3
  __m64 v89; // mm0
  __m64 v90; // mm1
  __m64 v91; // mm2
  __m64 v92; // mm3
  __m64 v93; // mm1
  __m64 v94; // mm2
  __m64 v95; // mm3
  __m64 v96; // mm0
  __m64 v97; // mm1
  __m64 v98; // mm3
  __m64 v99; // mm2
  __m64 v100; // mm0
  __m64 v101; // mm1
  __m64 v102; // mm2
  __m64 v103; // mm3
  __m64 *v104; // esi
  unsigned int *v105; // edi
  __m64 v106; // mm6
  __m64 v107; // mm7
  int n; // ebx
  int v109; // ecx
  __m64 v110; // mm0
  __m64 v111; // mm1
  __m64 v112; // mm2
  __m64 v113; // mm3
  __m64 v114; // mm0
  __m64 v115; // mm1
  __m64 v116; // mm2
  __m64 v117; // mm3
  __m64 v118; // mm1
  __m64 v119; // mm2
  __m64 v120; // mm3
  __m64 v121; // mm0
  __m64 v122; // mm1
  __m64 v123; // mm3
  __m64 v124; // mm2
  __m64 v125; // mm0
  __m64 v126; // mm1
  __m64 v127; // mm2
  __m64 v128; // mm3
  __m64 v129; // [esp+4h] [ebp-10h]
  __m64 v130; // [esp+4h] [ebp-10h]
  __m64 v131; // [esp+4h] [ebp-10h]
  __m64 v132; // [esp+Ch] [ebp-8h]
  __m64 v133; // [esp+Ch] [ebp-8h]
  __m64 v134; // [esp+Ch] [ebp-8h]

  if ( (*(_DWORD *)(a1 + 8840) & 0x8000000) != 0 )
  {
    v2 = (__m64 *)(a1 + 8768);
    v3 = *(__m64 *)(a1 + 8776);
    v4 = *(__m64 *)(a1 + 8784);
    v5 = *(__m64 *)(a1 + 8760);
    v6 = (__m64 *)a1;
    for ( i = 0; ; ++i )
    {
      v8 = *(_DWORD *)(a1 + 4 * i + 8800);
      if ( v8 == 0 )
        break;
      v9 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * i + 8640), v5), 5u);
      do
      {
        v10 = _m_pmulhw(
                _m_psubsw(_m_psubsw((__m64)v6->m64_u64, v4), _m_psllwi(_m_pmulhw(v3, (__m64)v2->m64_u64), 2u)),
                v5);
        v11 = _m_paddsw(v3, _m_paddsw(v10, v10));
        v12 = _m_pmulhw(v11, v5);
        v13 = _m_paddsw(v12, v12);
        v14 = _m_psubsw(_m_psubsw(v6[1], v4), v13);
        v15 = _m_paddsw(v4, v13);
        v16 = _m_psllwi(_m_pmulhw(v11, (__m64)v2->m64_u64), 2u);
        v6->m64_u64 = (unsigned __int64)v15;
        v17 = _m_pmulhw(_m_psubsw(v14, v16), v5);
        v18 = _m_paddsw(v11, _m_paddsw(v17, v17));
        v19 = _m_pmulhw(v18, v5);
        v20 = _m_paddsw(v19, v19);
        v21 = _m_psubsw(_m_psubsw(v6[2], v15), v20);
        v22 = _m_paddsw(v15, v20);
        v23 = _m_psllwi(_m_pmulhw(v18, (__m64)v2->m64_u64), 2u);
        v6[1].m64_u64 = (unsigned __int64)v22;
        v24 = _m_pmulhw(_m_psubsw(v21, v23), v5);
        v25 = _m_paddsw(v18, _m_paddsw(v24, v24));
        v26 = _m_pmulhw(v25, v5);
        v27 = _m_paddsw(v26, v26);
        v28 = _m_psubsw(_m_psubsw(v6[3], v22), v27);
        v29 = _m_paddsw(v22, v27);
        v30 = _m_psllwi(_m_pmulhw(v25, (__m64)v2->m64_u64), 2u);
        v6[2].m64_u64 = (unsigned __int64)v29;
        v31 = _m_pmulhw(_m_psubsw(v28, v30), v5);
        v3 = _m_paddsw(v25, _m_paddsw(v31, v31));
        v32 = _m_pmulhw(v3, v5);
        v4 = _m_paddsw(v29, _m_paddsw(v32, v32));
        v6[3].m64_u64 = (unsigned __int64)v4;
        v5 = _m_paddsw(v5, v9);
        v6 += 4;
        v8 -= 4;
      }
      while ( v8 != 0 );
    }
    *(__m64 *)(a1 + 8776) = v3;
    *(__m64 *)(a1 + 8784) = v4;
    *(__m64 *)(a1 + 8760) = v5;
  }
  v33 = (__m64 *)a1;
  v34 = *(unsigned int **)(a1 + 8792);
  v35 = *(__m64 *)(a1 + 8704);
  v36 = *(__m64 *)(a1 + 8712);
  for ( j = 0; ; ++j )
  {
    v38 = *(_DWORD *)(a1 + 4 * j + 8800);
    if ( v38 == 0 )
      break;
    v129 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * j + 0x2000), v35), 5u);
    v132 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * j + 8256), v36), 5u);
    do
    {
      v39 = _m_pmaddwd((__m64)v33->m64_u64, v35);
      v40 = _m_pmaddwd((__m64)v33->m64_u64, v36);
      v41 = _m_pmaddwd(v33[1], v35);
      v42 = _m_pmaddwd(v33[1], v36);
      v43 = _m_paddd(v39, v39);
      v44 = _m_paddd(v40, v40);
      v45 = _m_paddd(v41, v41);
      v46 = _m_paddd(v42, v42);
      *v34 = _mm_cvtsi64_si32(
               _m_paddsw(
                 _m_punpcklwd(
                   _m_psradi(_m_paddsw(v43, _m_psrlqi(v43, 0x20u)), 0x10u),
                   _m_psradi(_m_paddsw(v44, _m_psrlqi(v44, 0x20u)), 0x10u)),
                 _mm_cvtsi32_si64(*v34)));
      v47 = v33[2];
      v48 = _m_paddsw(
              _m_punpcklwd(
                _m_psradi(_m_paddsw(v45, _m_psrlqi(v45, 0x20u)), 0x10u),
                _m_psradi(_m_paddsw(v46, _m_psrlqi(v46, 0x20u)), 0x10u)),
              _mm_cvtsi32_si64(v34[1]));
      v49 = v33[3];
      v50 = _m_pmaddwd(v47, v35);
      v34[1] = _mm_cvtsi64_si32(v48);
      v51 = _m_pmaddwd(v47, v36);
      v52 = _m_pmaddwd(v49, v36);
      v53 = _m_pmaddwd(v33[3], v35);
      v54 = _m_paddd(v50, v50);
      v55 = _m_paddd(v51, v51);
      v56 = _m_paddd(v53, v53);
      v57 = _m_paddd(v52, v52);
      v34[2] = _mm_cvtsi64_si32(
                 _m_paddsw(
                   _m_punpcklwd(
                     _m_psradi(_m_paddsw(v54, _m_psrlqi(v54, 0x20u)), 0x10u),
                     _m_psradi(_m_paddsw(v55, _m_psrlqi(v55, 0x20u)), 0x10u)),
                   _mm_cvtsi32_si64(v34[2])));
      v35 = _m_paddsw(v35, v129);
      v36 = _m_paddsw(v36, v132);
      v34[3] = _mm_cvtsi64_si32(
                 _m_paddsw(
                   _m_punpcklwd(
                     _m_psradi(_m_paddsw(v56, _m_psrlqi(v56, 0x20u)), 0x10u),
                     _m_psradi(_m_paddsw(v57, _m_psrlqi(v57, 0x20u)), 0x10u)),
                   _mm_cvtsi32_si64(v34[3])));
      v33 += 4;
      v34 += 4;
      v38 -= 4;
    }
    while ( v38 != 0 );
  }
  *(__m64 *)(a1 + 8704) = v35;
  result = a1 + 8712;
  *(__m64 *)(a1 + 8712) = v36;
  if ( (*(_DWORD *)(a1 + 8840) & 0x40000000) != 0 )
  {
    v59 = (__m64 *)a1;
    v60 = *(unsigned int **)(a1 + 8792);
    v61 = *(__m64 *)(a1 + 8720);
    for ( k = 0; ; ++k )
    {
      v63 = *(_DWORD *)(a1 + 4 * k + 8800);
      if ( v63 == 0 )
        break;
      v64 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * k + 8320), v61), 5u);
      do
      {
        v65 = _m_pmaddwd((__m64)v59->m64_u64, v61);
        v66 = _m_pmaddwd(v59[1], v61);
        v67 = _m_pmaddwd(v59[2], v61);
        v68 = _m_pmaddwd(v59[3], v61);
        v69 = _m_paddd(v65, v65);
        v70 = _m_paddd(v66, v66);
        v71 = _m_psradi(_m_paddsw(v69, _m_psrlqi(v69, 0x20u)), 0x10u);
        v72 = _m_psradi(_m_paddsw(v70, _m_psrlqi(v70, 0x20u)), 0x10u);
        v73 = _m_paddsw(_m_punpcklwd(v72, v72), _mm_cvtsi32_si64(v60[2049]));
        v74 = _m_paddd(v67, v67);
        v75 = _m_paddd(v68, v68);
        v60[2048] = _mm_cvtsi64_si32(_m_paddsw(_m_punpcklwd(v71, v71), _mm_cvtsi32_si64(v60[2048])));
        v60[2049] = _mm_cvtsi64_si32(v73);
        v76 = _m_psradi(_m_paddsw(v74, _m_psrlqi(v74, 0x20u)), 0x10u);
        v77 = _m_psradi(_m_paddsw(v75, _m_psrlqi(v75, 0x20u)), 0x10u);
        v78 = _m_paddsw(_m_punpcklwd(v77, v77), _mm_cvtsi32_si64(v60[2051]));
        v61 = _m_paddsw(v61, v64);
        v60[2050] = _mm_cvtsi64_si32(_m_paddsw(_m_punpcklwd(v76, v76), _mm_cvtsi32_si64(v60[2050])));
        v60[2051] = _mm_cvtsi64_si32(v78);
        v59 += 4;
        v60 += 4;
        v63 -= 4;
      }
      while ( v63 != 0 );
    }
    result = a1 + 8720;
    *(__m64 *)(a1 + 8720) = v61;
    if ( *(int *)(a1 + 8840) < 0 )
    {
      v79 = (__m64 *)a1;
      v80 = *(unsigned int **)(a1 + 8792);
      v81 = *(__m64 *)(a1 + 8728);
      v82 = *(__m64 *)(a1 + 8736);
      for ( m = 0; ; ++m )
      {
        v84 = *(_DWORD *)(a1 + 4 * m + 8800);
        if ( v84 == 0 )
          break;
        v130 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * m + 8384), v81), 5u);
        v133 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * m + 8448), v82), 5u);
        do
        {
          v85 = _m_pmaddwd((__m64)v79->m64_u64, v81);
          v86 = _m_pmaddwd((__m64)v79->m64_u64, v82);
          v87 = _m_pmaddwd(v79[1], v81);
          v88 = _m_pmaddwd(v79[1], v82);
          v89 = _m_paddd(v85, v85);
          v90 = _m_paddd(v86, v86);
          v91 = _m_paddd(v87, v87);
          v92 = _m_paddd(v88, v88);
          v80[4096] = _mm_cvtsi64_si32(
                        _m_paddsw(
                          _m_punpcklwd(
                            _m_psradi(_m_paddsw(v89, _m_psrlqi(v89, 0x20u)), 0x10u),
                            _m_psradi(_m_paddsw(v90, _m_psrlqi(v90, 0x20u)), 0x10u)),
                          _mm_cvtsi32_si64(v80[4096])));
          v93 = v79[2];
          v94 = _m_paddsw(
                  _m_punpcklwd(
                    _m_psradi(_m_paddsw(v91, _m_psrlqi(v91, 0x20u)), 0x10u),
                    _m_psradi(_m_paddsw(v92, _m_psrlqi(v92, 0x20u)), 0x10u)),
                  _mm_cvtsi32_si64(v80[4097]));
          v95 = v79[3];
          v96 = _m_pmaddwd(v93, v81);
          v80[4097] = _mm_cvtsi64_si32(v94);
          v97 = _m_pmaddwd(v93, v82);
          v98 = _m_pmaddwd(v95, v82);
          v99 = _m_pmaddwd(v79[3], v81);
          v100 = _m_paddd(v96, v96);
          v101 = _m_paddd(v97, v97);
          v102 = _m_paddd(v99, v99);
          v103 = _m_paddd(v98, v98);
          v80[4098] = _mm_cvtsi64_si32(
                        _m_paddsw(
                          _m_punpcklwd(
                            _m_psradi(_m_paddsw(v100, _m_psrlqi(v100, 0x20u)), 0x10u),
                            _m_psradi(_m_paddsw(v101, _m_psrlqi(v101, 0x20u)), 0x10u)),
                          _mm_cvtsi32_si64(v80[4098])));
          v81 = _m_paddsw(v81, v130);
          v82 = _m_paddsw(v82, v133);
          v80[4099] = _mm_cvtsi64_si32(
                        _m_paddsw(
                          _m_punpcklwd(
                            _m_psradi(_m_paddsw(v102, _m_psrlqi(v102, 0x20u)), 0x10u),
                            _m_psradi(_m_paddsw(v103, _m_psrlqi(v103, 0x20u)), 0x10u)),
                          _mm_cvtsi32_si64(v80[4099])));
          v79 += 4;
          v80 += 4;
          v84 -= 4;
        }
        while ( v84 != 0 );
      }
      *(__m64 *)(a1 + 8728) = v81;
      *(__m64 *)(a1 + 8736) = v82;
      v104 = (__m64 *)a1;
      v105 = *(unsigned int **)(a1 + 8792);
      v106 = *(__m64 *)(a1 + 8744);
      v107 = *(__m64 *)(a1 + 8752);
      for ( n = 0; ; ++n )
      {
        v109 = *(_DWORD *)(a1 + 4 * n + 8800);
        if ( v109 == 0 )
          break;
        v131 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * n + 8512), v106), 5u);
        v134 = _m_psrawi(_m_psubsw(*(__m64 *)(a1 + 8 * n + 8576), v107), 5u);
        do
        {
          v110 = _m_pmaddwd((__m64)v104->m64_u64, v106);
          v111 = _m_pmaddwd((__m64)v104->m64_u64, v107);
          v112 = _m_pmaddwd(v104[1], v106);
          v113 = _m_pmaddwd(v104[1], v107);
          v114 = _m_paddd(v110, v110);
          v115 = _m_paddd(v111, v111);
          v116 = _m_paddd(v112, v112);
          v117 = _m_paddd(v113, v113);
          v105[6144] = _mm_cvtsi64_si32(
                         _m_paddsw(
                           _m_punpcklwd(
                             _m_psradi(_m_paddsw(v114, _m_psrlqi(v114, 0x20u)), 0x10u),
                             _m_psradi(_m_paddsw(v115, _m_psrlqi(v115, 0x20u)), 0x10u)),
                           _mm_cvtsi32_si64(v105[6144])));
          v118 = v104[2];
          v119 = _m_paddsw(
                   _m_punpcklwd(
                     _m_psradi(_m_paddsw(v116, _m_psrlqi(v116, 0x20u)), 0x10u),
                     _m_psradi(_m_paddsw(v117, _m_psrlqi(v117, 0x20u)), 0x10u)),
                   _mm_cvtsi32_si64(v105[6145]));
          v120 = v104[3];
          v121 = _m_pmaddwd(v118, v106);
          v105[6145] = _mm_cvtsi64_si32(v119);
          v122 = _m_pmaddwd(v118, v107);
          v123 = _m_pmaddwd(v120, v107);
          v124 = _m_pmaddwd(v104[3], v106);
          v125 = _m_paddd(v121, v121);
          v126 = _m_paddd(v122, v122);
          v127 = _m_paddd(v124, v124);
          v128 = _m_paddd(v123, v123);
          v105[6146] = _mm_cvtsi64_si32(
                         _m_paddsw(
                           _m_punpcklwd(
                             _m_psradi(_m_paddsw(v125, _m_psrlqi(v125, 0x20u)), 0x10u),
                             _m_psradi(_m_paddsw(v126, _m_psrlqi(v126, 0x20u)), 0x10u)),
                           _mm_cvtsi32_si64(v105[6146])));
          v106 = _m_paddsw(v106, v131);
          v107 = _m_paddsw(v107, v134);
          v105[6147] = _mm_cvtsi64_si32(
                         _m_paddsw(
                           _m_punpcklwd(
                             _m_psradi(_m_paddsw(v127, _m_psrlqi(v127, 0x20u)), 0x10u),
                             _m_psradi(_m_paddsw(v128, _m_psrlqi(v128, 0x20u)), 0x10u)),
                           _mm_cvtsi32_si64(v105[6147])));
          v104 += 4;
          v105 += 4;
          v109 -= 4;
        }
        while ( v109 != 0 );
      }
      *(__m64 *)(a1 + 8744) = v106;
      result = a1 + 8752;
      *(__m64 *)(a1 + 8752) = v107;
    }
  }
  _m_empty();
  return result;
}

