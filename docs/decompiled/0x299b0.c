// sub_299B0 @ 0x299b0 size 0x672
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_299B0@<eax>(_DWORD *a1@<eax>)
{
  int v2; // eax
  int v3; // ebx
  int v4; // edx
  int v5; // esi
  unsigned int v6; // ebx
  int v7; // edi
  int v8; // ecx
  int v9; // eax
  int v10; // edx
  int v11; // ebx
  int v12; // esi
  int v13; // ecx
  int v14; // edi
  int v15; // edx
  int v16; // eax
  int v17; // ecx
  int v18; // edx
  int v19; // ecx
  unsigned int v20; // eax
  int v21; // ecx
  int v22; // edx
  int v23; // eax
  int v24; // ecx
  int v25; // esi
  int v26; // eax
  int v27; // eax
  int v28; // ecx
  int v29; // esi
  int v30; // eax
  int v31; // eax
  int v32; // ecx
  int v33; // esi
  int v34; // eax
  int v35; // eax
  int v36; // ecx
  int v37; // esi
  int v38; // eax
  int v39; // eax
  int v40; // ecx
  int v41; // esi
  int v42; // eax
  int v43; // eax
  int v44; // ebx
  int v45; // esi
  int v46; // eax
  int v47; // eax
  int v48; // edi
  int v49; // esi
  int v50; // edi
  int v51; // ecx
  int v52; // edx
  unsigned int v53; // edx
  int v54; // eax
  int v55; // ebx
  int v56; // ecx
  int v57; // edx
  unsigned int v58; // ebx
  unsigned int v59; // ecx
  unsigned int v60; // edx
  int v61; // eax
  int v62; // esi
  int v63; // edi
  int v64; // eax
  int v65; // ebx
  int v66; // ecx
  int v67; // edx
  int v68; // ebx
  int v69; // ecx
  int v70; // edx
  int v71; // ecx
  int v72; // esi
  int v73; // ebx
  _WORD *v74; // edi
  int v75; // eax
  int v76; // ecx
  int v77; // edx
  int v78; // ebx
  int v79; // ecx
  int v80; // edx
  _WORD *v81; // esi
  int v82; // eax
  int v83; // ebx
  int v84; // ecx
  int v85; // edx
  int v86; // edi
  __m64 v87; // mm2
  __m64 v88; // mm3
  __m64 v89; // mm4
  unsigned int v90; // eax
  __m64 v91; // mm1
  _WORD *v92; // edx
  unsigned int v93; // eax
  unsigned int v94; // ebx
  __m64 v95; // mm1
  unsigned int v96; // edx
  int v97; // eax
  unsigned int v98; // ebx
  int v99; // eax
  int v100; // ebx
  _WORD *v101; // edi
  int v102; // ecx
  int v103; // edx
  int v104; // ebx
  int v105; // ecx
  int v106; // edx
  int result; // eax
  int v108; // ebx
  int v109; // ecx
  int v110; // edx

  if ( a1[4] == 0 )
    goto LABEL_108;
  do
  {
    if ( (((unsigned int)&loc_3FFFC + 4) & a1[6]) != 0 )
      goto LABEL_58;
    while ( 1 )
    {
      v2 = a1[6];
      v3 = (a1[75] + a1[5]) & 0x7FFFFFF;
      v4 = a1[15];
      a1[5] = v3;
      a1[14] = v4;
      if ( (v2 & 0x40) == 0 )
      {
        v5 = v3;
        v6 = (v3 & 0x6000000u) >> 25;
        v7 = v5;
        v8 = *(_DWORD *)(a1[77] + 4 * v6);
        v9 = a1[25];
        v10 = *(_DWORD *)(a1[76] + 4 * v6);
        v11 = a1[15];
        v12 = (v8 ^ v5) >> 16;
        v13 = a1[24];
        v14 = (v10 ^ v7) >> 16;
        v15 = a1[23];
        if ( v9 != 0 )
          v9 = (v12 * v9) >> 10;
        if ( v13 != 0 )
          v13 = (v14 * v13) >> 11;
        if ( v15 != 0 )
          v15 = (v14 * v15) >> 11;
        a1[78] = v13;
        a1[14] = v11 + v9;
        a1[79] = v15;
      }
      v16 = a1[6];
      v17 = a1[68];
      v18 = a1[16];
      if ( v18 - 134152192 >= 0 )
        goto LABEL_17;
      if ( v18 == a1[66] || (v16 & 0x20) != 0 && v17 - 1 < 0 )
      {
        v19 = v17 - 1;
        if ( v19 < 0 )
        {
          v20 = v16 & 0xFFFFFFFC;
          a1[16] = a1[30] << 16;
          v21 = 1;
        }
        else
        {
          if ( v19 - 1 >= 0 )
          {
LABEL_17:
            a1[6] = v16 | 0x20000;
            goto LABEL_22;
          }
          if ( (v16 & 0x20) == 0 )
            goto LABEL_22;
          v20 = v16 | 0x10;
          v21 = 2;
          a1[16] = (2047 - (dword_43BB0[a1[30]] >> 4)) << 16;
        }
        a1[6] = v20;
        a1[68] = v21;
        v22 = a1[v21 + 69];
        a1[67] = a1[v21 + 72];
        a1[66] = v22;
      }
LABEL_22:
      if ( (a1[6] & 0x8000000) != 0 )
      {
        v23 = a1[17];
        v24 = a1[18];
        if ( v23 != v24 )
        {
          v25 = a1[65];
          if ( v23 - v24 < 0 )
          {
            v26 = v25 + v23;
            if ( v24 - v26 < 0 )
LABEL_28:
              v26 = a1[18];
          }
          else
          {
            v26 = v23 - v25;
            if ( v26 - v24 < 0 )
              goto LABEL_28;
          }
          a1[17] = v26;
        }
      }
      v27 = a1[16];
      v28 = a1[66];
      if ( v27 != v28 )
      {
        v29 = a1[67];
        if ( v27 - v28 < 0 )
        {
          v30 = v29 + v27;
          if ( v28 - v30 < 0 )
LABEL_35:
            v30 = a1[66];
        }
        else
        {
          v30 = v27 - v29;
          if ( v30 - v28 < 0 )
            goto LABEL_35;
        }
        a1[16] = v30;
      }
      v31 = a1[19];
      v32 = a1[61];
      if ( v31 != v32 )
      {
        v33 = a1[64];
        if ( v31 - v32 < 0 )
        {
          v34 = v33 + v31;
          if ( v32 - v34 < 0 )
LABEL_42:
            v34 = a1[61];
        }
        else
        {
          v34 = v31 - v33;
          if ( v34 - v32 < 0 )
            goto LABEL_42;
        }
        a1[19] = v34;
      }
      v35 = a1[20];
      v36 = a1[62];
      if ( v35 != v36 )
      {
        v37 = a1[64];
        if ( v35 - v36 < 0 )
        {
          v38 = v37 + v35;
          if ( v36 - v38 < 0 )
LABEL_49:
            v38 = a1[62];
        }
        else
        {
          v38 = v35 - v37;
          if ( v38 - v36 < 0 )
            goto LABEL_49;
        }
        a1[20] = v38;
      }
      v39 = a1[21];
      v40 = a1[63];
      if ( v39 != v40 )
      {
        v41 = a1[64];
        if ( v39 - v40 < 0 )
        {
          v42 = v41 + v39;
          if ( v40 - v42 < 0 )
LABEL_56:
            v42 = a1[63];
        }
        else
        {
          v42 = v39 - v41;
          if ( v42 - v40 < 0 )
            goto LABEL_56;
        }
        a1[21] = v42;
      }
LABEL_58:
      v43 = a1[6];
      v44 = (int)a1[16] >> 16;
      if ( (v43 & 2) != 0 )
      {
        v44 = 0;
      }
      else if ( (v43 & 0x11) != 0 )
      {
        v44 = dword_41BB0[v44];
      }
      v45 = v44 + a1[79] + a1[19];
      a1[30] = v44;
      v46 = v45 + a1[26];
      if ( v46 - 2047 >= 0 )
        v46 = 2047;
      a1[44] = dword_43BB0[v46] & 0xFFFFFFE0;
      v47 = a1[6];
      v48 = v45;
      v49 = a1[20] + v45;
      v50 = a1[21] + v48;
      v51 = v49 + a1[27];
      v52 = v50 + a1[27];
      if ( v51 - 2047 >= 0 )
        v51 = 2047;
      if ( v52 - 2047 >= 0 )
        v52 = 2047;
      v53 = dword_43BB0[v52] & 0xFFFFFFE0;
      a1[38] = dword_43BB0[v51] & 0xFFFFFFE0;
      a1[41] = v53;
      if ( v47 < 0 )
      {
        v54 = v49 + a1[28];
        v55 = v50 + a1[28];
        v56 = v49 + a1[29];
        v57 = v50 + a1[29];
        if ( v54 - 2047 >= 0 )
          v54 = 2047;
        if ( v55 - 2047 >= 0 )
          v55 = 2047;
        if ( v56 - 2047 >= 0 )
          v56 = 2047;
        if ( v57 - 2047 >= 0 )
          v57 = 2047;
        v58 = dword_43BB0[v55] & 0xFFFFFFE0;
        v59 = dword_43BB0[v56] & 0xFFFFFFE0;
        v60 = dword_43BB0[v57] & 0xFFFFFFE0;
        a1[47] = dword_43BB0[v54] & 0xFFFFFFE0;
        a1[50] = v58;
        a1[53] = v59;
        a1[56] = v60;
      }
      v61 = a1[6];
      v62 = a1[17];
      v63 = 0;
      if ( (v61 & 0x8000000) != 0 )
      {
        if ( (v61 & 0x4000) == 0 || v62 != 134152192 )
        {
          if ( (v61 & 0x400) != 0 )
            v62 = a1[18];
          v63 = (unsigned int)(v62 >> 16) < a1[78] ? -2047 : (v62 >> 16) - a1[78] - 2047;
          a1[6] = v61 | 0x8000;
        }
        a1[35] = dword_43BB0[v63] & 0xFFFFFFE0;
      }
      v64 = a1[6];
      if ( (((unsigned int)&loc_3FFFC + 4) & v64) == 0 )
        break;
      v65 = a1[44];
      v66 = a1[38];
      v67 = a1[41];
      a1[34] = a1[35];
      a1[43] = v65;
      a1[37] = v66;
      a1[40] = v67;
      if ( v64 < 0 )
      {
        v68 = a1[50];
        v69 = a1[53];
        v70 = a1[56];
        a1[46] = a1[47];
        a1[49] = v68;
        a1[52] = v69;
        a1[55] = v70;
      }
      a1[6] = v64 & 0xFFFBFFFF;
    }
    v71 = a1[1];
    v72 = a1[35];
    v73 = a1[44];
    v74 = (_WORD *)(*a1 + 8 * v71);
    v75 = a1[6];
    a1[1] = v71 + 1;
    v76 = a1[38];
    v77 = a1[41];
    v74[4320] = v72;
    v74[4160] = v73;
    v74[4096] = v76;
    v74[4128] = v77;
    if ( v75 < 0 )
    {
      v78 = a1[50];
      v79 = a1[53];
      v80 = a1[56];
      v74[4192] = a1[47];
      v74[4224] = v78;
      v74[4256] = v79;
      v74[4288] = v80;
    }
    v81 = (_WORD *)a1[8];
    v82 = a1[6];
    v83 = a1[10];
    v84 = -128;
    v85 = a1[3] + 128;
    a1[3] = v85;
    v86 = *a1 + 8 * v85;
    if ( ((unsigned int)&_ImageBase & v82) != 0 )
    {
      do
LABEL_105:
        *(_WORD *)(v86 + 8 * v84++) = 0;
      while ( v84 != 0 );
      goto LABEL_106;
    }
    v87 = _mm_cvtsi32_si64(0xDCDCDCDC);
    v88 = _mm_cvtsi32_si64((a1[14] << 16) | (unsigned int)(unsigned __int16)-*((_WORD *)a1 + 28));
    v89 = _mm_cvtsi32_si64(0x7FFF7FFFu);
    v90 = ((v83 << 16) | 0x7FFF) - v83;
    v91 = _mm_cvtsi32_si64(v90);
    v92 = (_WORD *)a1[9];
    while ( 1 )
    {
      LOWORD(v90) = *v92;
      v93 = v90 << 16;
      v94 = a1[14] + v83;
      LOWORD(v93) = *v81;
      v95 = _m_pand(v91, v89);
      v96 = v94 >> 15;
      v83 = v94 & 0x7FFF;
      v97 = _mm_cvtsi64_si32(_m_pmaddwd(_m_pxor(_mm_cvtsi32_si64(v93), v87), v95));
      v91 = _m_paddw(v95, v88);
      v90 = v97 >> 17;
      v81 += v96;
      *(_WORD *)(v86 + 8 * v84) = v90;
      v92 = v81 + 1;
      if ( (int)v81 - a1[11] + 2 >= 0 )
        break;
LABEL_95:
      if ( ++v84 == 0 )
      {
        a1[10] = v83;
        a1[8] = v81;
        a1[9] = v92;
        goto LABEL_106;
      }
    }
    v90 = a1[11] - a1[12];
    if ( v90 != 0 )
    {
      if ( (int)v81 - a1[11] < 0 )
        goto LABEL_101;
      do
      {
        v98 = a1[13] + v83;
        v81 = (_WORD *)((char *)&v81[v98 >> 15] - v90);
        v83 = v98 & 0x7FFF;
      }
      while ( (int)v81 - a1[11] >= 0 );
      v91 = _mm_cvtsi32_si64(((v83 << 16) | 0x7FFFu) - v83);
      v90 = a1[11];
      v92 = v81 + 1;
      if ( (int)((int)v81 - v90 + 2) >= 0 )
LABEL_101:
        v92 = (_WORD *)a1[12];
      goto LABEL_95;
    }
    if ( (int)v81 - a1[11] < 0 )
    {
      v92 = v81;
      goto LABEL_95;
    }
    a1[6] |= (unsigned int)sub_30000;
    if ( ++v84 != 0 )
      goto LABEL_105;
LABEL_106:
    v99 = a1[6];
    v100 = a1[4] - 128;
    a1[4] = v100;
  }
  while ( (v99 & 0x20000) == 0 && v100 != 0 );
LABEL_108:
  v101 = (_WORD *)*a1;
  v102 = a1[37];
  v103 = a1[40];
  v101[4360] = a1[43];
  v101[4352] = v102;
  v101[4356] = v103;
  v104 = a1[49];
  v105 = a1[52];
  v106 = a1[55];
  v101[4364] = a1[46];
  v101[4368] = v104;
  v101[4372] = v105;
  v101[4376] = v106;
  result = a1[34];
  v108 = a1[31];
  v109 = a1[32];
  v110 = a1[33];
  v101[4380] = result;
  v101[4384] = v108;
  v101[4388] = v109;
  v101[4392] = v110;
  _m_empty();
  return result;
}

