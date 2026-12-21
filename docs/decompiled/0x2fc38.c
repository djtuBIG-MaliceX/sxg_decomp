// sub_2FC38 @ 0x2fc38 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FC38(int a1)
{
  return *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 16);
}

