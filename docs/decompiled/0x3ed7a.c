// sub_3ED7A @ 0x3ed7a size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_UNKNOWN **sub_3ED7A()
{
  unsigned __int8 v0; // al
  unsigned __int8 v1; // cl
  unsigned __int8 v2; // al

  v0 = byte_52A18[(unsigned __int8)byte_CF1A9];
  if ( v0 < 0x80u )
    return off_53F88[v0];
  v1 = byte_CF1AA;
  v2 = v0 & 0x7F;
  if ( (unsigned __int8)byte_CF1AA >= 9u )
    v1 = 0;
  return (&off_54040[9 * v2])[v1];
}

