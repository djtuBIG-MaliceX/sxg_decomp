// sub_2FE98 @ 0x2fe98 size 0x29
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FE98(int a1, int a2)
{
  int v2; // ecx
  int result; // eax
  int v4; // esi

  v2 = *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 20);
  if ( v2 == 0 )
    return 0;
  v4 = a2 + 1;
  do
  {
    result = a1 + *(_DWORD *)(a1 + 4 * v2 + 16);
    --v4;
    v2 = *(_DWORD *)(result + 16);
  }
  while ( v4 != 0 );
  return result;
}

