// sub_12A76 @ 0x12a76 size 0x10
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12A76(int a1)
{
  return (*(int (__stdcall **)(_DWORD))(**(_DWORD **)(a1 + 12) + 8))(*(_DWORD *)(a1 + 12));
}

