// sub_3DEBB @ 0x3debb size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DEBB(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF2B9[result] = *(_BYTE *)(a1 + 362);
  return result;
}

