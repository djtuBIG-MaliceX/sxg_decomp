// sub_3FCCA @ 0x3fcca size 0x3d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __usercall sub_3FCCA@<al>(unsigned __int8 a1@<al>)
{
  unsigned __int8 result; // al
  char *v2; // esi

  result = byte_502C8[a1];
  if ( result < 0x40u )
  {
    v2 = &byte_CF260[288 * result];
    sub_33546((int)v2);
    v2[104] = v2[1];
    v2[105] = v2[2];
    return sub_322C7((int)v2, v2[3]);
  }
  return result;
}

