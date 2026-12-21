// sub_18C7D @ 0x18c7d size 0xc2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_18C7D(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // edx
  int v6; // esi
  int v7; // edi
  int v8; // ecx
  int v9; // eax
  int v10; // ebx
  int v12; // [esp+Ch] [ebp-Ch]

  sub_27F76(1);
  v6 = a1 + 8 * a3;
  v7 = a2 + 4 * a3;
  v8 = -a3;
  do
  {
    v9 = (int)(*(float *)(v6 + 8 * v8) * ((double)a4 * 0.0009765625)) + *(__int16 *)(v7 + 4 * v8);
    v10 = (int)(*(float *)(v6 + 8 * v8 + 4) * ((double)a5 * 0.0009765625)) + *(__int16 *)(v7 + 4 * v8 + 2);
    if ( v9 > 0x7FFF )
    {
      v9 = 0x7FFF;
    }
    else if ( v9 < -32768 )
    {
      v9 = -32768;
    }
    if ( v10 > 0x7FFF )
    {
      v10 = 0x7FFF;
    }
    else if ( v10 < -32768 )
    {
      v10 = -32768;
    }
    *(_WORD *)(v7 + 4 * v8) = v9;
    v5 |= v10 | v9;
    *(_WORD *)(v7 + 4 * v8++ + 2) = v10;
  }
  while ( v8 != 0 );
  v12 = v5;
  sub_27F76(0);
  return v12 == 0;
}

