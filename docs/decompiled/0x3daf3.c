// sub_3DAF3 @ 0x3daf3 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DAF3(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF289[result] = *(_BYTE *)(a1 + 333);
  return result;
}

