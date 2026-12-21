// sub_2FC1A @ 0x2fc1a size 0xf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_2FC1A(int a1)
{
  return *(_WORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 40);
}

