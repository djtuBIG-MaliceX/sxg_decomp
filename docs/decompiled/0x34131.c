// sub_34131 @ 0x34131 size 0x52
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_34131(_BYTE *a1, char a2, int a3)
{
  _BYTE *result; // eax

  result = a1;
  if ( a1[46] != 0 )
  {
    if ( a1[7] != 0 )
    {
      return (_BYTE *)sub_3A818(a1, a2);
    }
    else if ( a1[5] == 1 )
    {
      return (_BYTE *)sub_36CE1(a1, a2);
    }
    else
    {
      byte_F4561 = a2;
      byte_F4560 = a2;
      byte_F4570 = 0;
      return (_BYTE *)sub_3A736(a1, &byte_F4560);
    }
  }
  return result;
}

