// sub_3CABF @ 0x3cabf size 0x32
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_3CABF(int a1)
{
  char *result; // eax

  result = &byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)];
  if ( result[6] == 2 && (*(_BYTE *)(a1 + 300) != 67 || result[7] == 0) )
    result[6] = 1;
  return result;
}

