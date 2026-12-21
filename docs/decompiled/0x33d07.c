// sub_33D07 @ 0x33d07 size 0x49
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__userpurge sub_33D07@<eax>(_BYTE *result@<eax>, unsigned __int8 a2@<cl>, char a3)
{
  int v3; // ecx
  char v4; // cl

  if ( a3 == 0 )
  {
    if ( a2 != 0 )
    {
      v3 = a2 - 1;
      if ( v3 == 0 )
      {
        result[180] = result[184];
        result[181] = result[185];
        return result;
      }
      if ( v3 != 1 )
        return result;
      v4 = result[183] + 64;
    }
    else
    {
      v4 = result[35] - 64;
    }
    result[180] = v4;
  }
  return result;
}

