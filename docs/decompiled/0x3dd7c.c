// sub_3DD7C @ 0x3dd7c size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DD7C(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF268[result] = *(_BYTE *)(a1 + 352);
  return result;
}

