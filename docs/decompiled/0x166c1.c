// sub_166C1 @ 0x166c1 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_166C1(int a1, int a2, int a3)
{
  int v3; // esi
  int v4; // edi
  int v5; // ecx
  int result; // eax
  int v7; // edx

  v3 = a1 + 8 * a3;
  v4 = a2 + 8 * a3;
  v5 = -a3;
  do
  {
    result = *(_DWORD *)(v3 + 8 * v5);
    v7 = *(_DWORD *)(v3 + 8 * v5 + 4);
    *(_DWORD *)(v4 + 8 * v5) = result;
    *(_DWORD *)(v4 + 8 * v5++ + 4) = v7;
  }
  while ( v5 != 0 );
  return result;
}

