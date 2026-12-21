// sub_3DEDB @ 0x3dedb size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DEDB(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF272[result] = *(_BYTE *)(a1 + 363);
  return result;
}

