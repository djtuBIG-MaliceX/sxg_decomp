// sub_2499C @ 0x2499c size 0x447
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_2499C(int a1, int a2)
{
  int v2; // ecx
  float *v3; // ebx
  int v4; // esi
  int v5; // edi
  double v6; // st7
  int v7; // eax
  int v8; // eax
  double v9; // st5
  double v10; // st7
  double v11; // st5
  double v12; // st7
  double v13; // st5
  double v14; // st7
  int v15; // eax
  int v16; // edx
  double v17; // st6
  double v18; // st5
  double v19; // st6
  double v20; // rtt
  int v21; // edx
  double v22; // st5
  double v23; // st4
  double v24; // st7
  double v25; // st4
  double v26; // st3
  int v27; // edx
  double v28; // st5
  double v29; // st4
  double v30; // st7
  double v31; // st5
  double v32; // st4
  int v33; // edx
  int v34; // eax
  double v35; // st7
  double v36; // st6
  int v37; // eax
  double v38; // st3
  double v39; // st7
  int v40; // eax
  double v41; // st4
  double v42; // st7
  __int16 v43; // fps
  bool v44; // c0
  bool v45; // c2
  bool v46; // c3

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    v4 = dword_CBBA0;
    LOWORD(v5) = dword_CE884;
    do
    {
      v6 = *v3 * flt_CBD6C + v3[1] * flt_CBD70;
      v7 = dword_CC04C;
      dword_CC04C = *(_DWORD *)v3;
      *(_DWORD *)v3 = v7;
      v8 = dword_CC050;
      dword_CC050 = *((_DWORD *)v3 + 1);
      *((_DWORD *)v3 + 1) = v8;
      v9 = flt_CBD74 * flt_CC01C;
      flt_CC01C = v6;
      v10 = flt_CBD7C * flt_CC020 + flt_CBD78 * v6 + v9;
      v11 = flt_CBD80 * flt_CC020;
      flt_CC020 = v10;
      v12 = flt_CBD88 * flt_CC024 + flt_CBD84 * v10 + v11;
      flt_CC024 = v12;
      v13 = v12;
      v14 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF48) & 0x7FFF));
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF54) & 0x7FFF)) = v14 * flt_CBD8C + v13;
      v15 = ((_WORD)v5 + (_WORD)dword_CBF4C) & 0x7FFF;
      v16 = ((_WORD)v5 + (_WORD)dword_CBF50) & 0x7FFF;
      v17 = flt_CBD9C * v14 + flt_CBD98 * *(float *)(v4 + 4 * v15);
      v18 = flt_CBDAC * v17;
      v19 = v17 * flt_CBDA4 + flt_CBDA0 * *(float *)(v4 + 4 * v16);
      v20 = v18 + flt_CBDA8 * *(float *)(v4 + 4 * v16);
      v21 = ((_WORD)v5 + (_WORD)dword_CBF5C) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF58) & 0x7FFF)) = v14 * flt_CBD94
                                                                       + flt_CBD90 * *(float *)(v4 + 4 * v15);
      *(float *)(v4 + 4 * v21) = v19;
      v22 = flt_CC038 * flt_CBE4C;
      v23 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF88) & 0x7FFF));
      flt_CC038 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF88) & 0x7FFF));
      v24 = flt_CBE54 * v20 + v22 + v23 * flt_CBE50;
      v25 = flt_CC03C * flt_CBE58;
      v26 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF8C) & 0x7FFF));
      flt_CC03C = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF8C) & 0x7FFF));
      v27 = ((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF98) & 0x7FFF)) = flt_CBE60 * v20 + v25 + v26 * flt_CBE5C;
      *(float *)(v4 + 4 * v27) = v24;
      v28 = flt_CC040 * flt_CBE84;
      v29 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF9C) & 0x7FFF));
      flt_CC040 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF9C) & 0x7FFF));
      v30 = flt_CBE8C * v20 + v28 + v29 * flt_CBE88;
      v31 = flt_CC044 * flt_CBE90;
      v32 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF));
      flt_CC044 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF));
      v33 = ((_WORD)v5 + (_WORD)dword_CBFB0) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFAC) & 0x7FFF)) = v20 * flt_CBE98 + v31 + v32 * flt_CBE94;
      *(float *)(v4 + 4 * v33) = v30;
      v34 = ((_WORD)v5 + (_WORD)dword_CBF60) & 0x7FFF;
      v35 = flt_CBE38 * *(float *)(v4 + 4 * v34);
      v36 = flt_CBE04 * *(float *)(v4 + 4 * v34)
          + (*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF64) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF68) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF6C) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF70) & 0x7FFF)))
          * flt_CBDF4;
      v37 = ((_WORD)v5 + (_WORD)dword_CBF94) & 0x7FFF;
      v38 = flt_CBE74 * *(float *)(v4 + 4 * v37);
      *(float *)&dword_CC04C = ((flt_CBE80 * v36 + flt_CBE7C * *(float *)(v4 + 4 * v37)) * flt_CBEA4
                              + *(float *)&dword_CC04C * flt_CBE9C)
                             * flt_CC058;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA8) & 0x7FFF)) = v36 * flt_CBE78 + v38;
      v39 = v35
          + (*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF74) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF78) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF7C) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF80) & 0x7FFF)))
          * flt_CBE28;
      v40 = ((_WORD)v5 + (_WORD)dword_CBF84) & 0x7FFF;
      v41 = flt_CBE3C * *(float *)(v4 + 4 * v40);
      *(float *)&dword_CC050 = ((flt_CBE48 * v39 + flt_CBE44 * *(float *)(v4 + 4 * v40)) * flt_CBE70
                              + *(float *)&dword_CC050 * flt_CBE68)
                             * flt_CC058;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF90) & 0x7FFF)) = v39 * flt_CBE40 + v41;
      v42 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v42;
      v45 = isnan(v42);
      v44 = v42 < 1.0;
      v46 = v42 == 1.0;
      if ( (v43 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CE884 = v5;
  }
}

