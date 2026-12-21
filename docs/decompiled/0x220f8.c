// sub_220F8 @ 0x220f8 size 0x162
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_220F8(int a1, int a2)
{
  int v2; // ecx
  float *v3; // ebx
  int v4; // edi
  double v5; // st7
  double v6; // st6
  int v7; // edx
  double v8; // st4
  double v9; // st6
  double v10; // st4
  double v11; // rt2
  double v12; // st4
  double v13; // st6
  double v14; // st4
  double v15; // st6
  double v16; // st7
  __int16 v17; // fps
  bool v18; // c0
  bool v19; // c2
  bool v20; // c3

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    LOWORD(v4) = dword_CC854;
    do
    {
      v5 = v3[1];
      v6 = *v3;
      v7 = dword_CC050;
      *(_DWORD *)v3 = dword_CC04C;
      *((_DWORD *)v3 + 1) = v7;
      v8 = flt_CBDB0 * flt_CC00C;
      flt_CC00C = v6;
      v9 = flt_CBDB8 * flt_CC010 + flt_CBDB4 * v6 + v8;
      v10 = flt_CBE54 * flt_CC010;
      flt_CC010 = v9;
      v11 = flt_CBE5C * flt_CC014 + flt_CBE58 * v9 + v10;
      v12 = flt_CBE18 * flt_CC000;
      flt_CC000 = v5;
      v13 = flt_CBE20 * flt_CC004 + flt_CBE1C * v5 + v12;
      v14 = flt_CBE24 * flt_CC004;
      flt_CC004 = v13;
      v15 = flt_CBE2C * flt_CC008 + flt_CBE28 * v13 + v14;
      flt_CC008 = v15;
      *(float *)&dword_CC050 = v15 * flt_CC058;
      flt_CC014 = v11;
      *(float *)&dword_CC04C = v11 * flt_CC058;
      v16 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v16;
      v19 = isnan(v16);
      v18 = v16 < 1.0;
      v20 = v16 == 1.0;
      if ( (v17 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v4 = ((_WORD)v4 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC854 = v4;
  }
}

