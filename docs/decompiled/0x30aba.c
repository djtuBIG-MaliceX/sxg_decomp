// sub_30ABA @ 0x30aba size 0x38
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_30ABA(int a1)
{
  _BYTE *result; // eax
  int i; // esi

  result = &unk_CF261;
  for ( i = 64; i != 0; --i )
  {
    if ( result[2] == (_BYTE)a1 && *result == BYTE2(a1) && result[1] == BYTE1(a1) )
      result[251] = -1;
    result += 288;
  }
  return result;
}

