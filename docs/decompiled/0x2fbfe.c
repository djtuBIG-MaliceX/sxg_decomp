// sub_2FBFE @ 0x2fbfe size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FBFE(int a1)
{
  return *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 32);
}

