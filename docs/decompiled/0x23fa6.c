// sub_23FA6 @ 0x23fa6 size 0x470
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_23FA6(float *a1, int a2)
{
  int v2; // ecx
  int v4; // esi
  int v5; // edi
  double v6; // st7
  int v7; // eax
  int v8; // eax
  double v9; // st5
  double v10; // st7
  double v11; // st5
  int v12; // eax
  double v13; // st7
  int v14; // eax
  double v15; // st6
  int v16; // eax
  int v17; // edx
  double v18; // st6
  double v19; // st7
  double v20; // rt2
  int v21; // eax
  double v22; // st6
  double v23; // st4
  double v24; // st6
  double v25; // st6
  double v26; // st7
  int v27; // edx
  double v28; // st4
  double v29; // st7
  __int16 v30; // fps
  bool v31; // c0
  bool v32; // c2
  bool v33; // c3

  v2 = a2;
  if ( a2 != 0 )
  {
    v4 = dword_CBBA0;
    LOWORD(v5) = dword_CE878;
    do
    {
      v6 = *a1 * flt_CBD6C + a1[1] * flt_CBD70;
      v7 = dword_CC04C;
      dword_CC04C = *(_DWORD *)a1;
      *(_DWORD *)a1 = v7;
      v8 = dword_CC050;
      dword_CC050 = *((_DWORD *)a1 + 1);
      *((_DWORD *)a1 + 1) = v8;
      v9 = flt_CBD74 * flt_CC010;
      flt_CC010 = v6;
      v10 = flt_CBD7C * flt_CC014 + flt_CBD78 * v6 + v9;
      v11 = flt_CBD80 * flt_CC014;
      flt_CC014 = v10;
      flt_CC018 = flt_CBD88 * flt_CC018 + flt_CBD84 * v10 + v11;
      v12 = ((_WORD)v5 + (_WORD)dword_CBF5C) & 0x7FFF;
      v13 = flt_CC034 * flt_CBDE8 + *(float *)(v4 + 4 * v12) * flt_CBDE4;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF70) & 0x7FFF)) = flt_CC034 * flt_CBDDC
                                                                       + *(float *)(v4 + 4 * v12) * flt_CBDD8;
      v14 = ((_WORD)v5 + (_WORD)dword_CBF64) & 0x7FFF;
      v15 = flt_CC038 * flt_CBE18 + *(float *)(v4 + 4 * v14) * flt_CBE14;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF88) & 0x7FFF)) = flt_CC038 * flt_CBDF4
                                                                       + *(float *)(v4 + 4 * v14) * flt_CBDF0;
      *(float *)&dword_CC050 = (v15 * flt_CBE80 + flt_CBE7C * *(float *)&dword_CC050) * flt_CC058;
      *(float *)&dword_CC04C = (v13 * flt_CBE74 + flt_CBE6C * *(float *)&dword_CC04C) * flt_CC058;
      v16 = ((_WORD)v5 + (_WORD)dword_CBF48) & 0x7FFF;
      v17 = ((_WORD)v5 + (_WORD)dword_CBF58) & 0x7FFF;
      v18 = flt_CBDA8 * flt_CC018 + flt_CBDA4 * *(float *)(v4 + 4 * v16);
      v19 = flt_CBDB4 * flt_CC018 + flt_CBDB0 * *(float *)(v4 + 4 * v16);
      v20 = flt_CBDCC * v19 + flt_CBDC8 * *(float *)(v4 + 4 * v17);
      v21 = ((_WORD)v5 + (_WORD)dword_CBF60) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF68) & 0x7FFF)) = v19 * flt_CBDC0
                                                                       + flt_CBDBC * *(float *)(v4 + 4 * v17);
      *(float *)(v4 + 4 * v21) = v18;
      v22 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF4C) & 0x7FFF));
      v23 = flt_CBD94 * flt_CC004;
      flt_CC004 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF4C) & 0x7FFF));
      v24 = flt_CBD9C * flt_CC008 + flt_CBD98 * v22 + v23;
      flt_CC008 = v24;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF6C) & 0x7FFF)) = v20 + v24 * flt_CBDD0;
      v25 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF80) & 0x7FFF)) * flt_CBE34
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF7C) & 0x7FFF)) * flt_CBE30
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF78) & 0x7FFF)) * flt_CBE2C
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF74) & 0x7FFF)) * flt_CBE28
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF54) & 0x7FFF)) * flt_CBE24
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF50) & 0x7FFF)) * flt_CBE20
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF4C) & 0x7FFF)) * flt_CBE1C;
      v26 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF)) * flt_CBEA0
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF)) * flt_CBE9C
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF9C) & 0x7FFF)) * flt_CBE98
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF98) & 0x7FFF)) * flt_CBE94
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF94) & 0x7FFF)) * flt_CBE90
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF90) & 0x7FFF)) * flt_CBE8C
          + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF8C) & 0x7FFF)) * flt_CBE88;
      v27 = ((_WORD)v5 + (_WORD)dword_CBFB0) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFAC) & 0x7FFF)) = v25;
      *(float *)(v4 + 4 * v27) = v26;
      v28 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF84) & 0x7FFF)) * flt_CBE38;
      flt_CC034 = v26 + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA8) & 0x7FFF)) * flt_CBEA4;
      flt_CC038 = v25 + v28;
      v29 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v29;
      v32 = isnan(v29);
      v31 = v29 < 1.0;
      v33 = v29 == 1.0;
      if ( (v30 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      a1 += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CE878 = v5;
  }
}

