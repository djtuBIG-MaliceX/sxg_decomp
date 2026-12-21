// sub_2FBB5 @ 0x2fbb5 size 0x15
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FBB5(int a1)
{
  return *(_DWORD *)(a1 + *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 24) + 16));
}

