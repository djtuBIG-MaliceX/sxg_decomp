// sub_12A66 @ 0x12a66 size 0x10
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12A66(int a1)
{
  return (*(int (__stdcall **)(_DWORD))(**(_DWORD **)(a1 + 12) + 4))(*(_DWORD *)(a1 + 12));
}

