// sub_3A133 @ 0x3a133 size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_WORD *__stdcall sub_3A133(int a1, unsigned __int16 a2)
{
  int v2; // edx
  _WORD *result; // eax

  v2 = 2;
  result = (_WORD *)(a1 + 18);
  do
  {
    if ( *result == 0xFFFF )
      *result = *(_WORD *)(a1 + 2 * a2 + 18);
    ++result;
    --v2;
  }
  while ( v2 != 0 );
  return result;
}

