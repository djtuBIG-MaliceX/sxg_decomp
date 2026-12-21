// sub_23A17 @ 0x23a17 size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_23A17(int a1, int a2, int a3)
{
  int v3; // esi
  int v4; // edi
  int v5; // ecx
  int v6; // edx
  int v7; // eax

  if ( a3 != 0 )
  {
    v3 = a1 + 8 * a3;
    v4 = a2 + 4 * a3;
    v5 = -a3;
    do
    {
      v6 = (int)*(float *)(v3 + 8 * v5 + 4);
      v7 = (int)*(float *)(v3 + 8 * v5);
      if ( v6 > 0x7FFF )
      {
        LOWORD(v6) = 0x7FFF;
      }
      else if ( v6 < -32768 )
      {
        LOWORD(v6) = 0x8000;
      }
      *(_WORD *)(v4 + 4 * v5 + 2) = v6;
      if ( v7 > 0x7FFF )
      {
        LOWORD(v7) = 0x7FFF;
      }
      else if ( v7 < -32768 )
      {
        LOWORD(v7) = 0x8000;
      }
      *(_WORD *)(v4 + 4 * v5++) = v7;
    }
    while ( v5 != 0 );
  }
}

