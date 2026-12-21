// sub_23944 @ 0x23944 size 0xa0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_23944(int a1, int a2)
{
  int v2; // ecx
  float *v3; // ebx
  int v4; // edi
  double v5; // st7
  double v6; // st6
  int v7; // edx
  double v8; // st7
  __int16 v9; // fps
  bool v10; // c0
  bool v11; // c2
  bool v12; // c3

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    LOWORD(v4) = dword_CC870;
    do
    {
      v5 = v3[1];
      v6 = *v3;
      v7 = dword_CC050;
      *(_DWORD *)v3 = dword_CC04C;
      *((_DWORD *)v3 + 1) = v7;
      *(float *)&dword_CC04C = v6 * flt_CC058;
      *(float *)&dword_CC050 = v5 * flt_CC058;
      v8 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v8;
      v11 = isnan(v8);
      v10 = v8 < 1.0;
      v12 = v8 == 1.0;
      if ( (v9 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v4 = ((_WORD)v4 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC870 = v4;
  }
}

