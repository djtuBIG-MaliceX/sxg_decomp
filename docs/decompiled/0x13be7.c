// sub_13BE7 @ 0x13be7 size 0x16
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13BE7(int a1)
{
  InterlockedIncrement((volatile LONG *)(a1 + 4));
  return *(_DWORD *)(a1 + 4);
}

