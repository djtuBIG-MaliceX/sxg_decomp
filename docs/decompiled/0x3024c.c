// sub_3024C @ 0x3024c size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3024C(int a1, int a2)
{
  int v2; // edx
  int v3; // esi
  int v4; // eax
  unsigned int v5; // ecx
  unsigned int i; // esi

  v2 = a2;
  v3 = *(_DWORD *)(a2 + 8);
  if ( *(_WORD *)(a2 + 4 * v3 + 42) == 8 )
  {
    v4 = sub_2FBCA(a2);
    v5 = *(_DWORD *)(v2 + *(_DWORD *)(v2 + 4 * *(_DWORD *)(v2 + 4 * v3 + 24) + 16));
    for ( i = 0; i < v5; ++i )
      *(_BYTE *)(i + v4) += 0x80;
  }
  return sub_30BD6(a1, v2);
}

