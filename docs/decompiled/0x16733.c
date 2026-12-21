// sub_16733 @ 0x16733 size 0x6b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_16733(_DWORD *a1, int *a2, int a3, unsigned __int8 a4)
{
  int v4; // eax
  int v7; // ebx
  int i; // ecx
  int v9; // edx
  int j; // ecx

  LOBYTE(v4) = a4;
  v7 = a4 | ((a4 | ((a4 | (a4 << 8)) << 8)) << 8);
  for ( i = a3 >> 3; i != 0; --i )
  {
    v4 = v7 ^ *a1;
    v9 = v7 ^ a1[1];
    *a2 = v4;
    a2[1] = v9;
    a1 += 2;
    a2 += 2;
  }
  for ( j = a3 & 7; j != 0; --j )
  {
    LOBYTE(v4) = a4 ^ *(_BYTE *)a1;
    *(_BYTE *)a2 = v4;
    a1 = (_DWORD *)((char *)a1 + 1);
    a2 = (int *)((char *)a2 + 1);
  }
  return v4;
}

