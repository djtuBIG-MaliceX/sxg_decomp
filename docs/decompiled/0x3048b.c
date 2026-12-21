// sub_3048B @ 0x3048b size 0x79
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 sub_3048B()
{
  char v0; // al
  __int16 v1; // cx
  __int16 v2; // si
  unsigned __int8 result; // al
  __int16 v4; // si
  int i; // edi

  v0 = sub_30336();
  LOBYTE(v1) = 0;
  HIBYTE(v1) = v0;
  v2 = v1;
  result = sub_30336();
  v4 = result + v2;
  if ( v4 > 0 )
  {
    for ( i = (unsigned __int16)v4; i != 0; --i )
    {
      result = sub_30336();
      if ( result == 0xF0 )
      {
        byte_E8CAE = 1;
        result = sub_323A4(&unk_CE928);
      }
      else if ( result < 0x80u )
      {
        if ( byte_E8CAE != 0 )
          result = sub_323AE(&unk_CE928, result);
      }
      else
      {
        if ( byte_E8CAE != 0 )
          result = sub_323A9(&unk_CE928);
        byte_E8CAE = 0;
      }
    }
  }
  return result;
}

