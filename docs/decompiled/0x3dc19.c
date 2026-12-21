// sub_3DC19 @ 0x3dc19 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DC19(int a1)
{
  int result; // eax

  result = 288 * *(unsigned __int8 *)(a1 + 320);
  byte_CF292[result] = *(_BYTE *)(a1 + 342);
  return result;
}

