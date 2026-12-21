// sub_38F80 @ 0x38f80 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_38F80@<eax>(int a1@<eax>, int a2@<ecx>)
{
  int result; // eax

  LOWORD(a1) = byte_F4906;
  LOWORD(a2) = (char)a2;
  result = a2 + a1;
  if ( (result & 0x8000u) != 0 )
    return 0;
  if ( (__int16)result > 127 )
    return 127;
  return result;
}

