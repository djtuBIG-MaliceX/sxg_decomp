// sub_2FE0E @ 0x2fe0e size 0x17
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FE0E(int a1)
{
  return *(_DWORD *)(sub_2FC8E(a1, *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 24)) + 56);
}

