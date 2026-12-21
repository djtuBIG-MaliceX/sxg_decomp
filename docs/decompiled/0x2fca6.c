// sub_2FCA6 @ 0x2fca6 size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_2FCA6(int a1)
{
  int v1; // ecx

  v1 = *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 24);
  return v1 != 0 && *(_DWORD *)(a1 + *(_DWORD *)(a1 + 4 * v1 + 16)) != 0;
}

