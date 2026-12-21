// sub_3DC99 @ 0x3dc99 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DC99(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF296[result] = *(_BYTE *)(a1 + 346);
  return result;
}

