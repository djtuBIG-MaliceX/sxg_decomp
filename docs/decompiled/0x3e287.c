// sub_3E287 @ 0x3e287 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E287(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF2AC[result] = *(_BYTE *)(a1 + 330);
  return result;
}

