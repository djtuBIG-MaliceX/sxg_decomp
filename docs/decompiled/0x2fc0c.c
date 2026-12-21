// sub_2FC0C @ 0x2fc0c size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FC0C(int a1)
{
  return *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 36);
}

