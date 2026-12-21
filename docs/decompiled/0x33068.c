// sub_33068 @ 0x33068 size 0x4c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_33068(int a1)
{
  int v1; // ecx
  char *v2; // esi
  __int16 *v3; // eax
  int i; // edi
  _BYTE *result; // eax
  _BYTE *v6; // ecx
  int j; // esi

  v1 = (unsigned __int8)sub_380C3(1);
  v2 = &byte_CF196;
  v3 = &word_542F8[16 * v1];
  for ( i = 10; i != 0; --i )
    *v2++ = *(_BYTE *)v3++;
  result = &unk_CF1A3;
  v6 = (char *)&unk_5430C + 32 * v1;
  for ( j = 6; j != 0; --j )
  {
    *result++ = *v6;
    v6 += 2;
  }
  return result;
}

