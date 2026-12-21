// sub_38EBA @ 0x38eba size 0xc6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_38EBA@<al>(int a1@<esi>)
{
  int v1; // ebx

  v1 = 0;
  if ( byte_CF1C6 != 64 )
    v1 = (__int16)((unsigned __int8)byte_CF1C6 - 64) * (*(__int16 *)(a1 + 110) - 32) / 32;
  if ( byte_CF1C5 != 64 )
    v1 += (__int16)((unsigned __int8)byte_CF1C5 - 64) * *(unsigned __int8 *)(a1 + 107) / 64;
  if ( byte_CF1C7 != 64 )
    v1 += (__int16)((unsigned __int8)byte_CF1C7 - 64) * *(unsigned __int8 *)(a1 + 109) / 64;
  if ( byte_CF1C8 != 64 )
    v1 += (__int16)((unsigned __int8)byte_CF1C8 - 64) * *(unsigned __int8 *)(a1 + 194) / 64;
  if ( byte_CF1C9 != 64 )
    LOWORD(v1) = (__int16)((unsigned __int8)byte_CF1C9 - 64) * *(unsigned __int8 *)(a1 + 195) / 64 + v1;
  if ( (__int16)v1 > 127 )
    LOWORD(v1) = 127;
  if ( (__int16)v1 < -127 )
    LOBYTE(v1) = -127;
  return v1;
}

