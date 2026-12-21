// sub_3342B @ 0x3342b size 0x9f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int16 __stdcall sub_3342B(int a1)
{
  int v1; // esi
  unsigned __int16 result; // ax
  int v3; // edi
  int v4; // eax
  int i; // edi
  int v6; // eax
  int v7; // edi

  v1 = a1;
  if ( (unsigned __int16)a1 > 0x200u )
    v1 = 512;
  result = dword_F4544;
  if ( (unsigned __int16)v1 <= (unsigned __int16)dword_F4544 )
  {
    if ( (_WORD)v1 == (_WORD)dword_F4544 )
      return result;
    v4 = sub_39169();
    if ( (unsigned __int16)v1 < (unsigned __int16)(512 - v4) )
    {
      for ( i = 512 - v4 - v1; (__int16)i > 0; i -= sub_391E9(v6) )
      {
        v6 = sub_392DC();
        if ( (v6 & 0x8000u) != 0 )
          break;
      }
    }
    result = dword_F4544 - v1;
    if ( (_WORD)dword_F4544 != (_WORD)v1 )
    {
      v7 = result;
      do
      {
        result = sub_39138();
        if ( result < 0x200u )
          result = sub_39199(result);
        --v7;
      }
      while ( v7 != 0 );
    }
  }
  else
  {
    result = v1 - dword_F4544;
    if ( (_WORD)v1 != (_WORD)dword_F4544 )
    {
      v3 = result;
      do
      {
        result = sub_391C2();
        if ( result < 0x200u )
          result = sub_39107(result);
        --v3;
      }
      while ( v3 != 0 );
    }
  }
  LOWORD(dword_F4544) = v1;
  return result;
}

