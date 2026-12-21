// sub_3E227 @ 0x3e227 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E227(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF2A9[result] = *(_BYTE *)(a1 + 334);
  return result;
}

