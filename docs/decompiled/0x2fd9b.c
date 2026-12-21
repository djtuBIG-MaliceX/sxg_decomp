// sub_2FD9B @ 0x2fd9b size 0x17
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FD9B(int a1)
{
  return *(_DWORD *)(sub_2FC8E(a1, *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 24)) + 36);
}

