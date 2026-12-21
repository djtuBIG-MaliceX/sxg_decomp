// sub_2FBCA @ 0x2fbca size 0x16
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FBCA(int a1)
{
  return *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 24) + 16) + a1 + 4;
}

