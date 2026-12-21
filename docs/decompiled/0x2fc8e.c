// sub_2FC8E @ 0x2fc8e size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FC8E(int a1, int a2)
{
  return a1 + *(_DWORD *)(a1 + 4 * *(_DWORD *)(*(_DWORD *)(a1 + 4 * a2 + 16) + a1) + 16);
}

