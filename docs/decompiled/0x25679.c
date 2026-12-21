// sub_25679 @ 0x25679 size 0x4f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_25679(float *a1, int a2)
{
  double v2; // st7
  int v3; // eax
  double v5; // st6
  double v6; // st5
  double v7; // st4
  double v8; // st3

  if ( a2 != 0 )
  {
    v2 = flt_CBEB0;
    v3 = a2 >> 1;
    v5 = flt_CBBBC;
    do
    {
      v6 = *a1 * v2;
      v7 = a1[1] * v5;
      v8 = a1[3] * v5;
      a1[2] = a1[2] * v2;
      a1[3] = v8;
      a1[1] = v7;
      *a1 = v6;
      --v3;
      a1 += 4;
    }
    while ( v3 != 0 );
  }
}

