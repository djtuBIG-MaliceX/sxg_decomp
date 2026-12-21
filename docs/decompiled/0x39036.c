// sub_39036 @ 0x39036 size 0x64
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void sub_39036()
{
  unsigned __int8 v0; // al
  unsigned __int8 *v1; // eax

  if ( byte_CF1C3 == 0 && byte_CF1C4 != 127 )
  {
    v0 = byte_502C8[(unsigned __int8)byte_CF1C4];
    if ( v0 < 0x40u )
    {
      v1 = (unsigned __int8 *)&byte_CF260[288 * v0];
      byte_F4903 = v1[14];
      if ( byte_F4903 == 0 )
        byte_F4903 = 64;
      byte_F4902 = v1[18];
      byte_F4901 = v1[19];
      sub_38A61(v1[11], v1[108]);
    }
  }
}

