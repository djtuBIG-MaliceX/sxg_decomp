// sub_22994 @ 0x22994 size 0x4ea
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_22994(int a1, int a2)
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
  double v33; // st7
  double v34; // st7
  __int16 v35; // fps
  double v36; // st7
  bool v37; // c0
  bool v38; // c2
  bool v39; // c3
  double v40; // st7
  double v41; // st7
  double v42; // st7
  double v43; // st7
  __int16 v44; // fps
  double v45; // st7
  bool v46; // c0
  bool v47; // c2
  bool v48; // c3
  double v49; // st7
  double v50; // st7
  double v51; // st7
  __int16 v52; // fps
  double v53; // st6
  bool v54; // c0
  bool v55; // c2
  bool v56; // c3
  double v57; // st6
  double v58; // st6
  double v59; // st6
  double v60; // st5
  double v61; // st5
  double v62; // st4
  double v63; // st7
  int v64; // eax
  double v65; // st7
  double v66; // st7
  __int16 v67; // fps
  bool v68; // c0
  bool v69; // c2
  bool v70; // c3
  float v71; // [esp+Ch] [ebp-3Ch]
  float v72; // [esp+10h] [ebp-38h]
  float v73; // [esp+14h] [ebp-34h]
  int v74; // [esp+18h] [ebp-30h]
  float v75; // [esp+1Ch] [ebp-2Ch]
  float v76; // [esp+20h] [ebp-28h]
  float v77; // [esp+24h] [ebp-24h]
  float v78; // [esp+28h] [ebp-20h]
  float v79; // [esp+2Ch] [ebp-1Ch]
  float v80; // [esp+30h] [ebp-18h]
  int v81; // [esp+34h] [ebp-14h]
  int v82; // [esp+38h] [ebp-10h]
  int v83; // [esp+3Ch] [ebp-Ch]
  float v84; // [esp+40h] [ebp-8h]
  float v85; // [esp+44h] [ebp-4h]

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    v4 = dword_CBBA0;
    LOWORD(v5) = dword_CC860;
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
        v32 = (v31 - flt_CBD84) * 4.0;
        v85 = flt_CBDC4 * v32 + 1.0;
        v33 = v32 * flt_CBD8C;
        v74 = (int)v33;
        v34 = v33 - (double)(int)v33;
        v78 = 1.0 - v34;
        v77 = v34;
        v36 = fabs(flt_CC048 - flt_CBD9C);
        v38 = isnan(v36);
        v37 = v36 < 1.0;
        v39 = v36 == 1.0;
        if ( (v35 & 0x100) == 0 )
          v36 = -(v36 - 2.0);
        v40 = (v36 - flt_CBDA0) * flt_CBDA8 + flt_CC028 * flt_CBDA4;
        flt_CC028 = v40;
        v41 = (v40 - flt_CBDAC) * 4.0;
        v79 = flt_CBE08 * v41 + 1.0;
        v42 = v41 * flt_CBDCC;
        v81 = (int)v42;
        v43 = v42 - (double)(int)v42;
        v84 = 1.0 - v43;
        v73 = v43;
        v45 = fabs(flt_CC048 - flt_CBDD8);
        v47 = isnan(v45);
        v46 = v45 < 1.0;
        v48 = v45 == 1.0;
        if ( (v44 & 0x100) == 0 )
          v45 = -(v45 - 2.0);
        v49 = (v45 - flt_CBDDC) * flt_CBDE4 + flt_CC034 * flt_CBDE0;
        flt_CC034 = v49;
        v50 = (v49 - flt_CBDE8) * 4.0;
        v76 = flt_CBE48 * v50 + 1.0;
        v51 = v50 * flt_CBE0C;
        v53 = fabs(flt_CC054 - flt_CBDEC);
        v55 = isnan(v53);
        v54 = v53 < 1.0;
        v56 = v53 == 1.0;
        if ( (v52 & 0x100) == 0 )
          v53 = -(v53 - 2.0);
        v57 = (v53 - flt_CBDF0) * flt_CBDF8 + flt_CC03C * flt_CBDF4;
        flt_CC03C = v57;
        v58 = (v57 - flt_CBDFC) * 4.0 * flt_CBE4C;
        v83 = (int)v58;
        v59 = v58 - (double)(int)v58;
        v82 = (int)v51;
        v60 = v51 - (double)(int)v51;
        v72 = 1.0 - v60;
        v71 = v60;
        v80 = v59;
        v75 = 1.0 - v59;
      }
      v61 = (*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v82 + (_WORD)dword_CBF84) & 0x7FFF)) * v72
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v82 + (_WORD)dword_CBF88) & 0x7FFF)) * v71)
          * v76;
      v62 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v83 + (_WORD)dword_CBF98) & 0x7FFF)) * v75
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v83 + (_WORD)dword_CBF9C) & 0x7FFF)) * v80;
      v63 = (*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v74 + (_WORD)dword_CBF58) & 0x7FFF)) * v78
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v74 + (_WORD)dword_CBF5C) & 0x7FFF)) * v77)
          * v85
          * flt_CBE88
          + v62 * flt_CBE90
          + flt_CBE8C * v61
          + flt_CC014 * flt_CBE80;
      *(float *)&dword_CC050 = ((*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v81 + (_WORD)dword_CBF6C) & 0x7FFF)) * v84
                               + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)v81 + (_WORD)dword_CBF70) & 0x7FFF)) * v73)
                              * v79
                              * flt_CBE9C
                              + flt_CBEA4 * v62
                              + v61 * flt_CBEA0
                              + flt_CC008 * flt_CBE98)
                             * flt_CC058;
      *(float *)&dword_CC04C = v63 * flt_CC058;
      v64 = ((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF;
      v65 = flt_CC014 + flt_CBE60 * flt_CC008;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF)) = flt_CC008 * flt_CBE6C;
      *(float *)(v4 + 4 * v64) = v65;
      v66 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v66;
      v69 = isnan(v66);
      v68 = v66 < 1.0;
      v70 = v66 == 1.0;
      if ( (v67 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC860 = v5;
  }
}

