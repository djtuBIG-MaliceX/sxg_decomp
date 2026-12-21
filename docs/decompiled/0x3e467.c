// sub_3E467 @ 0x3e467 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3E467(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF2BD[result] = *(_BYTE *)(a1 + 334);
  return result;
}

