// sub_3C339 @ 0x3c339 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_3C339@<eax>(unsigned __int8 a1@<al>, unsigned __int8 a2@<cl>, unsigned __int8 a3)
{
  int v3; // eax
  int result; // eax

  v3 = a1 - a2;
  if ( v3 < 0 )
    v3 = 0;
  result = (v3 << 16) / (unsigned __int16)word_51250[a3];
  if ( result > 0xFFFF )
    return 0xFFFF;
  return result;
}

