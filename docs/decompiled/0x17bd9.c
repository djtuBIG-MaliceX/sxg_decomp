// sub_17BD9 @ 0x17bd9 size 0x15
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_17BD9@<eax>(int result@<eax>, int a2@<ecx>)
{
  if ( a2 != 1 )
  {
    if ( a2 == 2 )
    {
      result >>= 1;
      return result;
    }
    if ( a2 != 3 )
      return result;
  }
  else
  {
    result *= 3;
  }
  result >>= 2;
  return result;
}

