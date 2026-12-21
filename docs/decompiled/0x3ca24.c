// sub_3CA24 @ 0x3ca24 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3CA24(int a1, unsigned __int8 a2)
{
  int v2; // ecx
  int result; // eax

  HIWORD(v2) = HIWORD(a1);
  LOWORD(v2) = *(char *)(a1 + 13);
  result = a2 * *(char *)(a1 + 12) / 64 + 2 * v2 - 128;
  if ( (__int16)(a2 * *(char *)(a1 + 12) / 64 + 2 * v2 - 128) <= 0 )
    result = 1;
  if ( (__int16)result > 127 )
    return 127;
  return result;
}

