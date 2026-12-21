// sub_2FBE0 @ 0x2fbe0 size 0xf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_2FBE0(int a1)
{
  return *(_WORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 28);
}

