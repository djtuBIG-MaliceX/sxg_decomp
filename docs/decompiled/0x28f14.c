// sub_28F14 @ 0x28f14 size 0xa95
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_28F14@<eax>(int a1@<eax>)
{
  int result; // eax
  int v3; // eax
  int v4; // ebx
  int v5; // edx
  int v6; // esi
  unsigned int v7; // ebx
  int v8; // edi
  int v9; // ecx
  int v10; // eax
  int v11; // edx
  int v12; // ebx
  int v13; // esi
  int v14; // ecx
  int v15; // edi
  int v16; // edx
  int v17; // eax
  int v18; // ecx
  int v19; // edx
  int v20; // ecx
  unsigned int v21; // eax
  int v22; // ecx
  int v23; // edx
  int v24; // eax
  int v25; // ecx
  int v26; // esi
  int v27; // eax
  int v28; // eax
  int v29; // ecx
  int v30; // esi
  int v31; // eax
  int v32; // eax
  int v33; // ecx
  int v34; // esi
  int v35; // eax
  int v36; // eax
  int v37; // ecx
  int v38; // esi
  int v39; // eax
  int v40; // eax
  int v41; // ecx
  int v42; // esi
  int v43; // eax
  int v44; // eax
  int v45; // ebx
  int v46; // esi
  int v47; // eax
  int v48; // eax
  int v49; // edi
  int v50; // esi
  int v51; // edi
  int v52; // ecx
  int v53; // edx
  int v54; // edx
  int v55; // eax
  int v56; // ebx
  int v57; // ecx
  int v58; // edx
  int v59; // ebx
  int v60; // ecx
  int v61; // edx
  int v62; // eax
  int v63; // esi
  int v64; // edi
  int v65; // eax
  int v66; // ebx
  int v67; // ecx
  int v68; // edx
  int v69; // ebx
  int v70; // ecx
  int v71; // edx
  double v72; // st5
  double v73; // st6
  double v74; // st7
  double v75; // st5
  double v76; // st6
  double v77; // st7
  unsigned __int16 *v78; // esi
  int v79; // eax
  int v80; // ebx
  int v81; // ecx
  int v82; // edx
  int v83; // edi
  unsigned __int16 *v84; // edx
  int v85; // eax
  unsigned int v86; // edx
  int v87; // eax
  unsigned int v88; // ebx
  int v89; // eax
  int v90; // ecx
  double v91; // st7
  double v92; // st6
  double v93; // st5
  double v94; // st6
  double v95; // st5
  double v96; // st6
  double v97; // st5
  double v98; // st6
  double v99; // st5
  double v100; // st4
  int v101; // ecx
  double v102; // st7
  double v103; // st6
  double v104; // st3
  double v105; // st5
  double v106; // st4
  double v107; // st3
  double v108; // st5
  double v109; // st4
  int v110; // ecx
  double v111; // st7
  double v112; // st4
  double v113; // st6
  double v114; // st5
  int v115; // ecx
  double v116; // st7
  double v117; // st6
  double v118; // st3
  double v119; // st5
  double v120; // st4
  double v121; // st3
  double v122; // st5
  double v123; // st4
  int v124; // ecx
  double v125; // st7
  double v126; // st6
  double v127; // st3
  double v128; // st5
  double v129; // st4
  double v130; // st3
  double v131; // st5
  double v132; // st4
  int v133; // ebx

  result = *(_DWORD *)(a1 + 16);
  if ( result == 0 )
    return result;
  do
  {
    if ( (((unsigned int)&loc_3FFFC + 4) & *(_DWORD *)(a1 + 24)) != 0 )
      goto LABEL_58;
    while ( 1 )
    {
      v3 = *(_DWORD *)(a1 + 24);
      v4 = (*(_DWORD *)(a1 + 300) + *(_DWORD *)(a1 + 20)) & 0x7FFFFFF;
      v5 = *(_DWORD *)(a1 + 60);
      *(_DWORD *)(a1 + 20) = v4;
      *(_DWORD *)(a1 + 56) = v5;
      if ( (v3 & 0x40) == 0 )
      {
        v6 = v4;
        v7 = (v4 & 0x6000000u) >> 25;
        v8 = v6;
        v9 = *(_DWORD *)(*(_DWORD *)(a1 + 308) + 4 * v7);
        v10 = *(_DWORD *)(a1 + 100);
        v11 = *(_DWORD *)(*(_DWORD *)(a1 + 304) + 4 * v7);
        v12 = *(_DWORD *)(a1 + 60);
        v13 = (v9 ^ v6) >> 16;
        v14 = *(_DWORD *)(a1 + 96);
        v15 = (v11 ^ v8) >> 16;
        v16 = *(_DWORD *)(a1 + 92);
        if ( v10 != 0 )
          v10 = (v13 * v10) >> 10;
        if ( v14 != 0 )
          v14 = (v15 * v14) >> 11;
        if ( v16 != 0 )
          v16 = (v15 * v16) >> 11;
        *(_DWORD *)(a1 + 312) = v14;
        *(_DWORD *)(a1 + 56) = v12 + v10;
        *(_DWORD *)(a1 + 316) = v16;
      }
      v17 = *(_DWORD *)(a1 + 24);
      v18 = *(_DWORD *)(a1 + 272);
      v19 = *(_DWORD *)(a1 + 64);
      if ( v19 - 134152192 >= 0 )
        goto LABEL_17;
      if ( v19 == *(_DWORD *)(a1 + 264) || (v17 & 0x20) != 0 && v18 - 1 < 0 )
      {
        v20 = v18 - 1;
        if ( v20 < 0 )
        {
          v21 = v17 & 0xFFFFFFFC;
          *(_DWORD *)(a1 + 64) = *(_DWORD *)(a1 + 120) << 16;
          v22 = 1;
        }
        else
        {
          if ( v20 - 1 >= 0 )
          {
LABEL_17:
            *(_DWORD *)(a1 + 24) = v17 | 0x20000;
            goto LABEL_22;
          }
          if ( (v17 & 0x20) == 0 )
            goto LABEL_22;
          v21 = v17 | 0x10;
          v22 = 2;
          *(_DWORD *)(a1 + 64) = (2047 - (dword_43BB0[*(_DWORD *)(a1 + 120)] >> 4)) << 16;
        }
        *(_DWORD *)(a1 + 24) = v21;
        *(_DWORD *)(a1 + 272) = v22;
        v23 = *(_DWORD *)(a1 + 4 * v22 + 276);
        *(_DWORD *)(a1 + 268) = *(_DWORD *)(a1 + 4 * v22 + 288);
        *(_DWORD *)(a1 + 264) = v23;
      }
LABEL_22:
      if ( (*(_DWORD *)(a1 + 24) & 0x8000000) != 0 )
      {
        v24 = *(_DWORD *)(a1 + 68);
        v25 = *(_DWORD *)(a1 + 72);
        if ( v24 != v25 )
        {
          v26 = *(_DWORD *)(a1 + 260);
          if ( v24 - v25 < 0 )
          {
            v27 = v26 + v24;
            if ( v25 - v27 < 0 )
LABEL_28:
              v27 = *(_DWORD *)(a1 + 72);
          }
          else
          {
            v27 = v24 - v26;
            if ( v27 - v25 < 0 )
              goto LABEL_28;
          }
          *(_DWORD *)(a1 + 68) = v27;
        }
      }
      v28 = *(_DWORD *)(a1 + 64);
      v29 = *(_DWORD *)(a1 + 264);
      if ( v28 != v29 )
      {
        v30 = *(_DWORD *)(a1 + 268);
        if ( v28 - v29 < 0 )
        {
          v31 = v30 + v28;
          if ( v29 - v31 < 0 )
LABEL_35:
            v31 = *(_DWORD *)(a1 + 264);
        }
        else
        {
          v31 = v28 - v30;
          if ( v31 - v29 < 0 )
            goto LABEL_35;
        }
        *(_DWORD *)(a1 + 64) = v31;
      }
      v32 = *(_DWORD *)(a1 + 76);
      v33 = *(_DWORD *)(a1 + 244);
      if ( v32 != v33 )
      {
        v34 = *(_DWORD *)(a1 + 256);
        if ( v32 - v33 < 0 )
        {
          v35 = v34 + v32;
          if ( v33 - v35 < 0 )
LABEL_42:
            v35 = *(_DWORD *)(a1 + 244);
        }
        else
        {
          v35 = v32 - v34;
          if ( v35 - v33 < 0 )
            goto LABEL_42;
        }
        *(_DWORD *)(a1 + 76) = v35;
      }
      v36 = *(_DWORD *)(a1 + 80);
      v37 = *(_DWORD *)(a1 + 248);
      if ( v36 != v37 )
      {
        v38 = *(_DWORD *)(a1 + 256);
        if ( v36 - v37 < 0 )
        {
          v39 = v38 + v36;
          if ( v37 - v39 < 0 )
LABEL_49:
            v39 = *(_DWORD *)(a1 + 248);
        }
        else
        {
          v39 = v36 - v38;
          if ( v39 - v37 < 0 )
            goto LABEL_49;
        }
        *(_DWORD *)(a1 + 80) = v39;
      }
      v40 = *(_DWORD *)(a1 + 84);
      v41 = *(_DWORD *)(a1 + 252);
      if ( v40 != v41 )
      {
        v42 = *(_DWORD *)(a1 + 256);
        if ( v40 - v41 < 0 )
        {
          v43 = v42 + v40;
          if ( v41 - v43 < 0 )
LABEL_56:
            v43 = *(_DWORD *)(a1 + 252);
        }
        else
        {
          v43 = v40 - v42;
          if ( v43 - v41 < 0 )
            goto LABEL_56;
        }
        *(_DWORD *)(a1 + 84) = v43;
      }
LABEL_58:
      v44 = *(_DWORD *)(a1 + 24);
      v45 = *(int *)(a1 + 64) >> 16;
      if ( (v44 & 2) != 0 )
      {
        v45 = 0;
      }
      else if ( (v44 & 0x11) != 0 )
      {
        v45 = dword_41BB0[v45];
      }
      v46 = v45 + *(_DWORD *)(a1 + 316) + *(_DWORD *)(a1 + 76);
      *(_DWORD *)(a1 + 120) = v45;
      v47 = v46 + *(_DWORD *)(a1 + 104);
      if ( v47 - 2047 >= 0 )
        v47 = 2047;
      *(_DWORD *)(a1 + 176) = dword_45BB8[v47];
      v48 = *(_DWORD *)(a1 + 24);
      v49 = v46;
      v50 = *(_DWORD *)(a1 + 80) + v46;
      v51 = *(_DWORD *)(a1 + 84) + v49;
      v52 = v50 + *(_DWORD *)(a1 + 108);
      v53 = v51 + *(_DWORD *)(a1 + 108);
      if ( v52 - 2047 >= 0 )
        v52 = 2047;
      if ( v53 - 2047 >= 0 )
        v53 = 2047;
      v54 = dword_45BB8[v53];
      *(_DWORD *)(a1 + 152) = dword_45BB8[v52];
      *(_DWORD *)(a1 + 164) = v54;
      if ( v48 < 0 )
      {
        v55 = v50 + *(_DWORD *)(a1 + 112);
        v56 = v51 + *(_DWORD *)(a1 + 112);
        v57 = v50 + *(_DWORD *)(a1 + 116);
        v58 = v51 + *(_DWORD *)(a1 + 116);
        if ( v55 - 2047 >= 0 )
          v55 = 2047;
        if ( v56 - 2047 >= 0 )
          v56 = 2047;
        if ( v57 - 2047 >= 0 )
          v57 = 2047;
        if ( v58 - 2047 >= 0 )
          v58 = 2047;
        v59 = dword_45BB8[v56];
        v60 = dword_45BB8[v57];
        v61 = dword_45BB8[v58];
        *(_DWORD *)(a1 + 188) = dword_45BB8[v55];
        *(_DWORD *)(a1 + 200) = v59;
        *(_DWORD *)(a1 + 212) = v60;
        *(_DWORD *)(a1 + 224) = v61;
      }
      v62 = *(_DWORD *)(a1 + 24);
      v63 = *(_DWORD *)(a1 + 68);
      v64 = 0;
      if ( (v62 & 0x8000000) != 0 )
      {
        if ( (v62 & 0x4000) == 0 || v63 != 134152192 )
        {
          if ( (v62 & 0x400) != 0 )
            v63 = *(_DWORD *)(a1 + 72);
          v64 = (unsigned int)(v63 >> 16) < *(_DWORD *)(a1 + 312) ? -2047 : (v63 >> 16) - *(_DWORD *)(a1 + 312) - 2047;
          *(_DWORD *)(a1 + 24) = v62 | 0x8000;
        }
        *(_DWORD *)(a1 + 140) = dword_45BB8[v64];
      }
      v65 = *(_DWORD *)(a1 + 24);
      if ( (((unsigned int)&loc_3FFFC + 4) & v65) == 0 )
        break;
      v66 = *(_DWORD *)(a1 + 176);
      v67 = *(_DWORD *)(a1 + 152);
      v68 = *(_DWORD *)(a1 + 164);
      *(_DWORD *)(a1 + 136) = *(_DWORD *)(a1 + 140);
      *(_DWORD *)(a1 + 172) = v66;
      *(_DWORD *)(a1 + 148) = v67;
      *(_DWORD *)(a1 + 160) = v68;
      if ( v65 < 0 )
      {
        v69 = *(_DWORD *)(a1 + 200);
        v70 = *(_DWORD *)(a1 + 212);
        v71 = *(_DWORD *)(a1 + 224);
        *(_DWORD *)(a1 + 184) = *(_DWORD *)(a1 + 188);
        *(_DWORD *)(a1 + 196) = v69;
        *(_DWORD *)(a1 + 208) = v70;
        *(_DWORD *)(a1 + 220) = v71;
      }
      *(_DWORD *)(a1 + 24) = v65 & 0xFFFBFFFF;
    }
    v72 = (*(float *)(a1 + 164) - *(float *)(a1 + 160)) * 0.03125;
    v73 = (*(float *)(a1 + 176) - *(float *)(a1 + 172)) * 0.03125;
    v74 = (*(float *)(a1 + 140) - *(float *)(a1 + 136)) * 0.03125;
    *(float *)(a1 + 156) = (*(float *)(a1 + 152) - *(float *)(a1 + 148)) * 0.03125;
    *(float *)(a1 + 168) = v72;
    *(float *)(a1 + 180) = v73;
    *(float *)(a1 + 144) = v74;
    if ( *(int *)(a1 + 24) < 0 )
    {
      v75 = (*(float *)(a1 + 200) - *(float *)(a1 + 196)) * 0.03125;
      v76 = (*(float *)(a1 + 212) - *(float *)(a1 + 208)) * 0.03125;
      v77 = (*(float *)(a1 + 224) - *(float *)(a1 + 220)) * 0.03125;
      *(float *)(a1 + 192) = (*(float *)(a1 + 188) - *(float *)(a1 + 184)) * 0.03125;
      *(float *)(a1 + 204) = v75;
      *(float *)(a1 + 216) = v76;
      *(float *)(a1 + 228) = v77;
    }
    v78 = *(unsigned __int16 **)(a1 + 32);
    v79 = *(_DWORD *)(a1 + 24);
    v80 = *(_DWORD *)(a1 + 40);
    v81 = -128;
    v82 = *(_DWORD *)(a1 + 12) + 128;
    *(_DWORD *)(a1 + 12) = v82;
    v83 = *(_DWORD *)(a1 + 8) + 8 * v82;
    if ( ((unsigned int)&_ImageBase & v79) != 0 )
    {
      do
LABEL_105:
        *(_DWORD *)(v83 + 8 * v81++ + 8196) = 0;
      while ( v81 != 0 );
      goto LABEL_106;
    }
    v84 = *(unsigned __int16 **)(a1 + 36);
    while ( 1 )
    {
      v85 = ((v80 * ((*v84 ^ 0x5CDC) - (*v78 ^ 0x5CDC))) >> 15) + (*v78 ^ 0x5CDC) - 0x8000;
      v86 = *(_DWORD *)(a1 + 56) + v80;
      v80 = v86 & 0x7FFF;
      *(_DWORD *)(v83 + 8 * v81 + 8196) = v85 >> 2;
      *(float *)(v83 + 8 * v81 + 8196) = (float)*(int *)(v83 + 8 * v81 + 8196);
      v78 += v86 >> 15;
      v84 = v78 + 1;
      if ( (int)v78 - *(_DWORD *)(a1 + 44) + 2 >= 0 )
        break;
LABEL_95:
      if ( ++v81 == 0 )
      {
        *(_DWORD *)(a1 + 40) = v80;
        *(_DWORD *)(a1 + 32) = v78;
        *(_DWORD *)(a1 + 36) = v84;
        goto LABEL_106;
      }
    }
    v87 = *(_DWORD *)(a1 + 44) - *(_DWORD *)(a1 + 48);
    if ( v87 != 0 )
    {
      if ( (int)v78 - *(_DWORD *)(a1 + 44) < 0 )
        goto LABEL_101;
      do
      {
        v88 = *(_DWORD *)(a1 + 52) + v80;
        v78 = (unsigned __int16 *)((char *)&v78[v88 >> 15] - v87);
        v80 = v88 & 0x7FFF;
      }
      while ( (int)v78 - *(_DWORD *)(a1 + 44) >= 0 );
      v84 = v78 + 1;
      if ( (int)v78 - *(_DWORD *)(a1 + 44) + 2 >= 0 )
LABEL_101:
        v84 = *(unsigned __int16 **)(a1 + 48);
      goto LABEL_95;
    }
    if ( (int)v78 - *(_DWORD *)(a1 + 44) < 0 )
    {
      v84 = v78;
      goto LABEL_95;
    }
    *(_DWORD *)(a1 + 24) |= (unsigned int)sub_30000;
    if ( ++v81 != 0 )
      goto LABEL_105;
LABEL_106:
    v89 = *(_DWORD *)(a1 + 24);
    v90 = -128;
    if ( (v89 & 0x8000000) != 0 && (v89 & 0x8000) != 0 )
    {
      v91 = *(float *)(a1 + 136);
      v92 = *(float *)(a1 + 128);
      v93 = *(float *)(a1 + 132);
      do
      {
        v94 = v92 + (*(float *)(v83 + 8 * v90 + 8196) - v93 - v92 * *(float *)(a1 + 124)) * v91;
        v95 = v93 + v94 * v91;
        *(float *)(v83 + 8 * v90 + 8196) = v95;
        v96 = v94 + (*(float *)(v83 + 8 * v90 + 8204) - v95 - v94 * *(float *)(a1 + 124)) * v91;
        v97 = v95 + v96 * v91;
        *(float *)(v83 + 8 * v90 + 8204) = v97;
        v98 = v96 + (*(float *)(v83 + 8 * v90 + 8212) - v97 - v96 * *(float *)(a1 + 124)) * v91;
        v99 = v97 + v98 * v91;
        *(float *)(v83 + 8 * v90 + 8212) = v99;
        v92 = v98 + (*(float *)(v83 + 8 * v90 + 8220) - v99 - v98 * *(float *)(a1 + 124)) * v91;
        v100 = v92 * v91;
        v91 = v91 + *(float *)(a1 + 144);
        v93 = v99 + v100;
        *(float *)(v83 + 8 * v90 + 8220) = v93;
        v90 += 4;
      }
      while ( v90 != 0 );
      *(float *)(a1 + 132) = v93;
      *(float *)(a1 + 128) = v92;
      *(float *)(a1 + 136) = v91;
    }
    if ( *(_DWORD *)(a1 + 108) - 2040 < 0 )
    {
      v101 = -128;
      v102 = *(float *)(a1 + 148);
      v103 = *(float *)(a1 + 160);
      do
      {
        v104 = *(float *)(v83 + 8 * v101 + 8196) * v103 + *(float *)(v83 + 8 * v101 + 4);
        v105 = *(float *)(v83 + 8 * v101 + 8204) * v102 + *(float *)(v83 + 8 * v101 + 8);
        v106 = *(float *)(v83 + 8 * v101 + 8204) * v103 + *(float *)(v83 + 8 * v101 + 12);
        *(float *)(v83 + 8 * v101) = *(float *)(v83 + 8 * v101 + 8196) * v102 + *(float *)(v83 + 8 * v101);
        *(float *)(v83 + 8 * v101 + 4) = v104;
        *(float *)(v83 + 8 * v101 + 12) = v106;
        *(float *)(v83 + 8 * v101 + 8) = v105;
        v107 = *(float *)(v83 + 8 * v101 + 8212) * v103 + *(float *)(v83 + 8 * v101 + 20);
        v108 = *(float *)(v83 + 8 * v101 + 8220) * v102 + *(float *)(v83 + 8 * v101 + 24);
        v109 = *(float *)(v83 + 8 * v101 + 8220) * v103 + *(float *)(v83 + 8 * v101 + 28);
        *(float *)(v83 + 8 * v101 + 16) = *(float *)(v83 + 8 * v101 + 8212) * v102 + *(float *)(v83 + 8 * v101 + 16);
        *(float *)(v83 + 8 * v101 + 20) = v107;
        *(float *)(v83 + 8 * v101 + 28) = v109;
        *(float *)(v83 + 8 * v101 + 24) = v108;
        v103 = v103 + *(float *)(a1 + 168);
        v102 = v102 + *(float *)(a1 + 156);
        v101 += 4;
      }
      while ( v101 != 0 );
      *(float *)(a1 + 160) = v103;
      *(float *)(a1 + 148) = v102;
    }
    if ( (*(_DWORD *)(a1 + 24) & 0x40000000) != 0 )
    {
      if ( *(_DWORD *)(a1 + 104) - 2040 < 0 )
      {
        v110 = -128;
        v111 = *(float *)(a1 + 172);
        do
        {
          v112 = *(float *)(v83 + 8 * v110 + 8204) * v111 + *(float *)(v83 + 8 * v110 + 8200);
          v113 = *(float *)(v83 + 8 * v110 + 8212) * v111 + *(float *)(v83 + 8 * v110 + 8208);
          v114 = *(float *)(v83 + 8 * v110 + 8220) * v111 + *(float *)(v83 + 8 * v110 + 8216);
          *(float *)(v83 + 8 * v110 + 0x2000) = *(float *)(v83 + 8 * v110 + 8196) * v111
                                              + *(float *)(v83 + 8 * v110 + 0x2000);
          *(float *)(v83 + 8 * v110 + 8200) = v112;
          *(float *)(v83 + 8 * v110 + 8216) = v114;
          *(float *)(v83 + 8 * v110 + 8208) = v113;
          v111 = v111 + *(float *)(a1 + 180);
          v110 += 4;
        }
        while ( v110 != 0 );
        *(float *)(a1 + 172) = v111;
      }
      if ( *(int *)(a1 + 24) < 0 )
      {
        if ( *(_DWORD *)(a1 + 112) - 2040 < 0 )
        {
          v115 = -128;
          v116 = *(float *)(a1 + 184);
          v117 = *(float *)(a1 + 196);
          do
          {
            v118 = *(float *)(v83 + 8 * v115 + 8196) * v117 + *(float *)(v83 + 8 * v115 + 16388);
            v119 = *(float *)(v83 + 8 * v115 + 8204) * v116 + *(float *)(v83 + 8 * v115 + 16392);
            v120 = *(float *)(v83 + 8 * v115 + 8204) * v117 + *(float *)(v83 + 8 * v115 + 16396);
            *(float *)(v83 + 8 * v115 + 0x4000) = *(float *)(v83 + 8 * v115 + 8196) * v116
                                                + *(float *)(v83 + 8 * v115 + 0x4000);
            *(float *)(v83 + 8 * v115 + 16388) = v118;
            *(float *)(v83 + 8 * v115 + 16396) = v120;
            *(float *)(v83 + 8 * v115 + 16392) = v119;
            v121 = *(float *)(v83 + 8 * v115 + 8212) * v117 + *(float *)(v83 + 8 * v115 + 16404);
            v122 = *(float *)(v83 + 8 * v115 + 8220) * v116 + *(float *)(v83 + 8 * v115 + 16408);
            v123 = *(float *)(v83 + 8 * v115 + 8220) * v117 + *(float *)(v83 + 8 * v115 + 16412);
            *(float *)(v83 + 8 * v115 + 16400) = *(float *)(v83 + 8 * v115 + 8212) * v116
                                               + *(float *)(v83 + 8 * v115 + 16400);
            *(float *)(v83 + 8 * v115 + 16404) = v121;
            *(float *)(v83 + 8 * v115 + 16412) = v123;
            *(float *)(v83 + 8 * v115 + 16408) = v122;
            v117 = v117 + *(float *)(a1 + 204);
            v116 = v116 + *(float *)(a1 + 192);
            v115 += 4;
          }
          while ( v115 != 0 );
          *(float *)(a1 + 196) = v117;
          *(float *)(a1 + 184) = v116;
        }
        if ( *(_DWORD *)(a1 + 116) - 2040 < 0 )
        {
          v124 = -128;
          v125 = *(float *)(a1 + 208);
          v126 = *(float *)(a1 + 220);
          do
          {
            v127 = *(float *)(v83 + 8 * v124 + 8196) * v126 + *(float *)(v83 + 8 * v124 + 24580);
            v128 = *(float *)(v83 + 8 * v124 + 8204) * v125 + *(float *)(v83 + 8 * v124 + 24584);
            v129 = *(float *)(v83 + 8 * v124 + 8204) * v126 + *(float *)(v83 + 8 * v124 + 24588);
            *(float *)(v83 + 8 * v124 + 24576) = *(float *)(v83 + 8 * v124 + 8196) * v125
                                               + *(float *)(v83 + 8 * v124 + 24576);
            *(float *)(v83 + 8 * v124 + 24580) = v127;
            *(float *)(v83 + 8 * v124 + 24588) = v129;
            *(float *)(v83 + 8 * v124 + 24584) = v128;
            v130 = *(float *)(v83 + 8 * v124 + 8212) * v126 + *(float *)(v83 + 8 * v124 + 24596);
            v131 = *(float *)(v83 + 8 * v124 + 8220) * v125 + *(float *)(v83 + 8 * v124 + 24600);
            v132 = *(float *)(v83 + 8 * v124 + 8220) * v126 + *(float *)(v83 + 8 * v124 + 24604);
            *(float *)(v83 + 8 * v124 + 24592) = *(float *)(v83 + 8 * v124 + 8212) * v125
                                               + *(float *)(v83 + 8 * v124 + 24592);
            *(float *)(v83 + 8 * v124 + 24596) = v130;
            *(float *)(v83 + 8 * v124 + 24604) = v132;
            *(float *)(v83 + 8 * v124 + 24600) = v131;
            v126 = v126 + *(float *)(a1 + 228);
            v125 = v125 + *(float *)(a1 + 216);
            v124 += 4;
          }
          while ( v124 != 0 );
          *(float *)(a1 + 220) = v126;
          *(float *)(a1 + 208) = v125;
        }
      }
    }
    result = *(_DWORD *)(a1 + 24);
    v133 = *(_DWORD *)(a1 + 16) - 128;
    *(_DWORD *)(a1 + 16) = v133;
  }
  while ( (result & 0x20000) == 0 && v133 != 0 );
  return result;
}

