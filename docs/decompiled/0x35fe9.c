// sub_35FE9 @ 0x35fe9 size 0x38
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_35FE9@<eax>(int result@<eax>, unsigned __int8 a2@<cl>)
{
  unsigned __int16 v2; // cx
  bool v3; // cc
  __int16 v4; // cx

  v2 = (2 * a2 - 128 - ((__int16)((2 * a2 - 128) * *(unsigned __int8 *)(result + 90)) >> 8)) << 6;
  v3 = *(_WORD *)(result + 70) <= v2;
  *(_WORD *)(result + 72) = v2;
  if ( !v3 )
  {
    v4 = *(_WORD *)(result + 74);
    if ( v4 != (__int16)0x8000 )
      *(_WORD *)(result + 74) = -v4;
  }
  return result;
}

