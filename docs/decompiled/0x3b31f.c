// sub_3B31F @ 0x3b31f size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B31F(int a1)
{
  int v2; // ecx

  *(_BYTE *)(a1 + 311) += *(_BYTE *)(a1 + 312);
  v2 = *(_DWORD *)(a1 + 272);
  *(_BYTE *)(a1 + 298) = 0;
  *(_BYTE *)(a1 + 299) = 0;
  *(_BYTE *)(a1 + 324) = 1;
  *(_DWORD *)(a1 + 284) = *(_DWORD *)(v2 + 8);
  return a1;
}

