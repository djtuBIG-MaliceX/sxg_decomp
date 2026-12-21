// sub_351C4 @ 0x351c4 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_351C4(int a1)
{
  int result; // eax

  result = sub_3BB77(a1);
  *(_BYTE *)(a1 + 313) = -16;
  *(_DWORD *)(a1 + 284) = sub_35145;
  return result;
}

