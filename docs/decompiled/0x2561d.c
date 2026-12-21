// sub_2561D @ 0x2561d size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_2561D(int a1, int a2)
{
  double v2; // st7
  int v3; // eax
  float *v4; // edx
  double v5; // st5
  double v6; // st4
  double v7; // st3

  if ( a2 != 0 && (dword_CBBA4 & 1) == 0 )
  {
    v2 = flt_CBBFC;
    v3 = a2 >> 1;
    v4 = (float *)(a1 + 0x2000);
    do
    {
      v5 = *v4 * v2;
      v6 = v4[1] * 0.0;
      v7 = v4[3] * 0.0;
      v4[2] = v4[2] * v2;
      v4[3] = v7;
      v4[1] = v6;
      *v4 = v5;
      --v3;
      v4 += 4;
    }
    while ( v3 != 0 );
  }
}

