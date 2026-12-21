// sub_255C1 @ 0x255c1 size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_255C1(int a1, int a2)
{
  double v2; // st7
  int v3; // eax
  float *v4; // edx
  double v5; // st6
  double v6; // st5
  double v7; // st4
  double v8; // st3

  if ( a2 != 0 && (dword_CBBA4 & 2) == 0 )
  {
    v2 = flt_CBBC0;
    v3 = a2 >> 1;
    v4 = (float *)(a1 + 0x4000);
    v5 = flt_CBBCC;
    do
    {
      v6 = *v4 * v2;
      v7 = v4[1] * v5;
      v8 = v4[3] * v5;
      v4[2] = v4[2] * v2;
      v4[3] = v8;
      v4[1] = v7;
      *v4 = v6;
      --v3;
      v4 += 4;
    }
    while ( v3 != 0 );
  }
}

