// sub_3DC79 @ 0x3dc79 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DC79(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF295[result] = *(_BYTE *)(a1 + 345);
  return result;
}

