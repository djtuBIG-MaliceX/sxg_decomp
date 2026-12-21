// sub_3B057 @ 0x3b057 size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B057(int a1)
{
  return ((*(_BYTE *)(*(_DWORD *)(a1 + 232) + 1) & 2) != 0) + 1;
}

