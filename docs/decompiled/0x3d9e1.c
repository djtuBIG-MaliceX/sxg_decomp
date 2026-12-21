// sub_3D9E1 @ 0x3d9e1 size 0x12
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3D9E1(int a1)
{
  char result; // al

  result = *(_BYTE *)(a1 + 335);
  byte_CF1DE = result;
  return result;
}

