// sub_256C8 @ 0x256c8 size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_256C8@<eax>(int result@<eax>, int a2@<edx>)
{
  if ( result < a2 )
  {
    if ( result - a2 + 0x8000 < 4 )
    {
      result = a2 + 4;
      if ( a2 + 4 >= 0x8000 )
        return a2 - 32764;
    }
  }
  else if ( result - a2 < 4 )
  {
    return a2 + 4;
  }
  return result;
}

