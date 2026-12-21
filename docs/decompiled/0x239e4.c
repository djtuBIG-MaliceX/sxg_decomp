// sub_239E4 @ 0x239e4 size 0x33
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_239E4(int a1, int a2, int a3)
{
  int v3; // esi
  int v4; // edi
  int v5; // ecx
  double v6; // st7

  if ( a3 != 0 )
  {
    v3 = a1 + 4 * a3;
    v4 = a2 + 8 * a3;
    v5 = -a3;
    do
    {
      v6 = (double)*(__int16 *)(v3 + 4 * v5);
      *(float *)(v4 + 8 * v5 + 4) = (float)*(__int16 *)(v3 + 4 * v5 + 2);
      *(float *)(v4 + 8 * v5++) = v6;
    }
    while ( v5 != 0 );
  }
}

