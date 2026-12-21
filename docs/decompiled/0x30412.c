// sub_30412 @ 0x30412 size 0x79
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_30412()
{
  char v0; // bl
  char result; // al
  int v2; // [esp+Bh] [ebp-9h]
  int v3; // [esp+Fh] [ebp-5h]
  unsigned __int8 v4; // [esp+13h] [ebp-1h]

  v4 = sub_30336();
  v0 = sub_30336() & 0x7F;
  LOBYTE(v2) = v0;
  result = sub_30336() & 0x7F;
  LOBYTE(v3) = result;
  if ( v4 == 0xF5 )
  {
    if ( v0 == 0 || v0 == 127 )
      byte_E8CA8 = 0;
    else
      byte_E8CA8 = v0 - 1;
  }
  else
  {
    result = (v4 >> 4) & 7;
    if ( result != 7 )
      return sub_3234C((v4 & 0xF) + 16 * byte_E8CA8, (v4 >> 4) & 7, v2, v3);
  }
  return result;
}

