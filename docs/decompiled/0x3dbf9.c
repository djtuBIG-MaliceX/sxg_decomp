// sub_3DBF9 @ 0x3dbf9 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DBF9(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF291[result] = *(_BYTE *)(a1 + 341);
  return result;
}

