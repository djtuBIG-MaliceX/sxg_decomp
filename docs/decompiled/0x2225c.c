// sub_2225C @ 0x2225c size 0x2bb
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_2225C(int a1, int a2)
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
  double v16; // st6
  double v17; // st7
  double v18; // st6
  int v19; // edx
  int v20; // eax
  int v21; // edx
  double v22; // st7
  __int16 v23; // fps
  bool v24; // c0
  bool v25; // c2
  bool v26; // c3
  float v27; // [esp+Ch] [ebp-8h]
  float v28; // [esp+10h] [ebp-4h]

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    v4 = dword_CBBA0;
    LOWORD(v5) = dword_CC858;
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
      v27 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF58) & 0x7FFF));
      v28 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF6C) & 0x7FFF));
      v16 = flt_CBE30 * flt_CC020;
      flt_CC020 = v27;
      v17 = flt_CBE3C * v28 + flt_CBE38 * flt_CC02C;
      flt_CC02C = v28;
      v18 = v16 + flt_CBE34 * v27;
      v19 = ((_WORD)v5 + (_WORD)dword_CBFA4) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBFA0) & 0x7FFF)) = flt_CBE64 * v18
                                                                       + flt_CBE68 * v17
                                                                       + flt_CBE60 * flt_CC008
                                                                       + flt_CC014;
      *(float *)(v4 + 4 * v19) = v17 * flt_CBE74 + v18 * flt_CBE70 + flt_CBE6C * flt_CC008;
      v20 = ((_WORD)v5 + (_WORD)dword_CBF84) & 0x7FFF;
      v21 = ((_WORD)v5 + (_WORD)dword_CBF98) & 0x7FFF;
      *(float *)&dword_CC04C = (flt_CBE80 * flt_CC014
                              + flt_CBE84 * flt_CC008
                              + flt_CBE88 * v27
                              + flt_CBE8C * *(float *)(v4 + 4 * v20)
                              + flt_CBE90 * *(float *)(v4 + 4 * v21))
                             * flt_CC058;
      *(float *)&dword_CC050 = (flt_CBE98 * flt_CC008
                              + flt_CBE94 * flt_CC014
                              + flt_CBE9C * v28
                              + flt_CBEA4 * *(float *)(v4 + 4 * v21)
                              + flt_CBEA0 * *(float *)(v4 + 4 * v20))
                             * flt_CC058;
      v22 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v22;
      v25 = isnan(v22);
      v24 = v22 < 1.0;
      v26 = v22 == 1.0;
      if ( (v23 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC858 = v5;
  }
}

