// sub_22E80 @ 0x22e80 size 0x486
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_22E80(int a1, int a2)
{
  int v2; // ecx
  float *v3; // ebx
  int v4; // esi
  int v5; // edi
  double v6; // st7
  double v7; // st6
  int v8; // edx
  double v9; // st4
  double v10; // st6
  double v11; // st4
  double v12; // rt2
  double v13; // st4
  double v14; // st6
  double v15; // st4
  double v16; // st7
  __int16 v17; // fps
  double v18; // st6
  bool v19; // c0
  bool v20; // c2
  bool v21; // c3
  __int16 v22; // fps
  bool v23; // c0
  bool v24; // c2
  bool v25; // c3
  __int16 v26; // fps
  double v27; // st7
  bool v28; // c0
  bool v29; // c2
  bool v30; // c3
  double v31; // st7
  double v32; // st7
  __int16 v33; // fps
  double v34; // st6
  bool v35; // c0
  bool v36; // c2
  bool v37; // c3
  double v38; // st7
  double v39; // st7
  __int16 v40; // fps
  double v41; // st7
  bool v42; // c0
  bool v43; // c2
  bool v44; // c3
  double v45; // st7
  double v46; // st7
  __int16 v47; // fps
  double v48; // st6
  bool v49; // c0
  bool v50; // c2
  bool v51; // c3
  double v52; // st7
  double v53; // st7
  __int16 v54; // fps
  double v55; // st7
  bool v56; // c0
  bool v57; // c2
  bool v58; // c3
  double v59; // st7
  double v60; // st7
  __int16 v61; // fps
  double v62; // st6
  bool v63; // c0
  bool v64; // c2
  bool v65; // c3
  double v66; // st7
  double v67; // st7
  double v68; // st5
  double v69; // st7
  int v70; // eax
  double v71; // st7
  double v72; // st7
  __int16 v73; // fps
  bool v74; // c0
  bool v75; // c2
  bool v76; // c3
  float v77; // [esp+Ch] [ebp-24h]
  float v78; // [esp+10h] [ebp-20h]
  float v79; // [esp+14h] [ebp-1Ch]
  int v80; // [esp+18h] [ebp-18h]
  float v81; // [esp+1Ch] [ebp-14h]
  float v82; // [esp+20h] [ebp-10h]
  int v83; // [esp+24h] [ebp-Ch]
  int v84; // [esp+28h] [ebp-8h]
  float v85; // [esp+2Ch] [ebp-4h]

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    v4 = dword_CBBA0;
    LOWORD(v5) = dword_CC864;
    do
    {
      v6 = v3[1];
      v7 = *v3;
      v8 = dword_CC050;
      *(_DWORD *)v3 = dword_CC04C;
      *((_DWORD *)v3 + 1) = v8;
      v9 = flt_CBDB0 * flt_CC00C;
      flt_CC00C = v7;
      v10 = flt_CBDB8 * flt_CC010 + flt_CBDB4 * v7 + v9;
      v11 = flt_CBE54 * flt_CC010;
      flt_CC010 = v10;
      v12 = flt_CBE5C * flt_CC014 + flt_CBE58 * v10 + v11;
      v13 = flt_CBE18 * flt_CC000;
      flt_CC000 = v6;
      v14 = flt_CBE20 * flt_CC004 + flt_CBE1C * v6 + v13;
      v15 = flt_CBE24 * flt_CC004;
      flt_CC004 = v14;
      flt_CC008 = flt_CBE2C * flt_CC008 + flt_CBE28 * v14 + v15;
      flt_CC014 = v12;
      if ( (v2 & 3) == 0 )
      {
        v16 = flt_CC048 + flt_CBD94;
        v18 = flt_CC054 + flt_CBEB4;
        v20 = isnan(v18);
        v19 = v18 < 1.0;
        v21 = v18 == 1.0;
        if ( (v17 & 0x100) == 0 )
          v18 = v18 - 2.0;
        flt_CC054 = v18;
        v24 = isnan(v16);
        v23 = v16 < 1.0;
        v25 = v16 == 1.0;
        if ( (v22 & 0x100) == 0 )
          v16 = v16 - 2.0;
        flt_CC048 = v16;
        v27 = fabs(v16 - flt_CBD70);
        v29 = isnan(v27);
        v28 = v27 < 1.0;
        v30 = v27 == 1.0;
        if ( (v26 & 0x100) == 0 )
          v27 = -(v27 - 2.0);
        v31 = (v27 - flt_CBD74) * flt_CBD80 + flt_CC01C * flt_CBD7C;
        flt_CC01C = v31;
        v32 = (v31 - flt_CBD84) * 4.0 * flt_CBD8C;
        v34 = fabs(flt_CC054 - flt_CBD88);
        v36 = isnan(v34);
        v35 = v34 < 1.0;
        v37 = v34 == 1.0;
        if ( (v33 & 0x100) == 0 )
          v34 = -(v34 - 2.0);
        v38 = v32 + v34 * flt_CBD90;
        v80 = (int)v38;
        v39 = v38 - (double)(int)v38;
        v82 = 1.0 - v39;
        v81 = v39;
        v41 = fabs(flt_CC048 - flt_CBD9C);
        v43 = isnan(v41);
        v42 = v41 < 1.0;
        v44 = v41 == 1.0;
        if ( (v40 & 0x100) == 0 )
          v41 = -(v41 - 2.0);
        v45 = (v41 - flt_CBDA0) * flt_CBDA8 + flt_CC028 * flt_CBDA4;
        flt_CC028 = v45;
        v46 = (v45 - flt_CBDAC) * 4.0 * flt_CBDCC;
        v48 = fabs(flt_CC054 - flt_CBDC8);
        v50 = isnan(v48);
        v49 = v48 < 1.0;
        v51 = v48 == 1.0;
        if ( (v47 & 0x100) == 0 )
          v48 = -(v48 - 2.0);
        v52 = v46 + v48 * flt_CBDD0;
        v83 = (int)v52;
        v53 = v52 - (double)(int)v52;
        v85 = 1.0 - v53;
        v79 = v53;
        v55 = fabs(flt_CC048 - flt_CBDD8);
        v57 = isnan(v55);
        v56 = v55 < 1.0;
        v58 = v55 == 1.0;
        if ( (v54 & 0x100) == 0 )
          v55 = -(v55 - 2.0);
        v59 = (v55 - flt_CBDDC) * flt_CBDE4 + flt_CC034 * flt_CBDE0;
        flt_CC034 = v59;
        v60 = (v59 - flt_CBDE8) * 4.0 * flt_CBE0C;
        v62 = fabs(flt_CC054 - flt_CBDEC);
        v64 = isnan(v62);
        v63 = v62 < 1.0;
        v65 = v62 == 1.0;
        if ( (v61 & 0x100) == 0 )
          v62 = -(v62 - 2.0);
        v66 = v60 + v62 * flt_CBE10;
        v84 = (int)v66;
        v67 = v66 - (double)(int)v66;
        v78 = 1.0 - v67;
        v77 = v67;
      }
      v68 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v84 + (_WORD)dword_CBF84) & 0x7FFF)) * v78
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v84 + (_WORD)dword_CBF88) & 0x7FFF)) * v77;
      v69 = (*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v80 + (_WORD)dword_CBF58) & 0x7FFF)) * v82
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v80 + (_WORD)dword_CBF5C) & 0x7FFF)) * v81)
          * flt_CBE88
          + flt_CBE8C * v68
          + flt_CC014 * flt_CBE80;
      *(float *)&dword_CC050 = ((*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v83 + (_WORD)dword_CBF6C) & 0x7FFF)) * v85
                               + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v83 + (_WORD)dword_CBF70) & 0x7FFF)) * v79)
                              * flt_CBE9C
                              + v68 * flt_CBEA0
                              + flt_CC008 * flt_CBE98)
                             * flt_CC058;
      *(float *)&dword_CC04C = v69 * flt_CC058;
      v70 = ((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF;
      v71 = flt_CC014 + flt_CBE60 * flt_CC008;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF)) = flt_CC008 * flt_CBE6C;
      *(float *)(v4 + 4 * v70) = v71;
      v72 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v72;
      v75 = isnan(v72);
      v74 = v72 < 1.0;
      v76 = v72 == 1.0;
      if ( (v73 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC864 = v5;
  }
}

