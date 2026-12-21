// sub_30374 @ 0x30374 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_30374@<eax>(int a1@<ebx>)
{
  __int16 v2; // dx

  if ( (unsigned int)(unsigned __int16)word_EB4B8 + 4 > 0x2800 )
    return 67;
  sub_302DA();
  sub_30307(1);
  sub_30307(a1);
  sub_30307(SBYTE1(a1));
  sub_30307(SBYTE2(a1));
  sub_302F2(v2);
  return 0;
}

