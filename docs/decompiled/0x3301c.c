// sub_3301C @ 0x3301c size 0x4c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_3301C(int a1)
{
  int v1; // ecx
  char *v2; // esi
  __int16 *v3; // eax
  int i; // edi
  _BYTE *result; // eax
  _BYTE *v6; // ecx
  int j; // esi

  v1 = (unsigned __int8)sub_380C3(0);
  v2 = &byte_CF182;
  v3 = &word_54098[16 * v1];
  for ( i = 10; i != 0; --i )
    *v2++ = *(_BYTE *)v3++;
  result = &unk_CF18E;
  v6 = (char *)&unk_540AC + 32 * v1;
  for ( j = 6; j != 0; --j )
  {
    *result++ = *v6;
    v6 += 2;
  }
  return result;
}

