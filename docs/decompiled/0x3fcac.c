// sub_3FCAC @ 0x3fcac size 0x1e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FCAC(int a1)
{
  *(_BYTE *)(a1 + 309) = 0;
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

