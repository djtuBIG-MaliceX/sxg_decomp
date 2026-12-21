// sub_3BB77 @ 0x3bb77 size 0x21
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_3BB77(_BYTE *a1)
{
  _BYTE *result; // eax
  _BYTE *v2; // ecx

  result = a1;
  v2 = a1 + 328;
  do
    *result++ = 0;
  while ( result != v2 );
  *v2 = -1;
  a1[326] = 0;
  return result;
}

