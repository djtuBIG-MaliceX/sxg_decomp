// sub_3055C @ 0x3055c size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_3055C(_BYTE *a1)
{
  _BYTE *result; // eax
  int i; // esi

  result = a1;
  for ( i = 16; i != 0; --i )
  {
    *result = result["MU128         " - a1];
    ++result;
  }
  return result;
}

