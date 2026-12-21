// sub_3CBA9 @ 0x3cba9 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_3CBA9(int a1)
{
  char *result; // eax

  result = &byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)];
  if ( result[46] == 0 )
    return (char *)sub_33546((int)&byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)]);
  return result;
}

