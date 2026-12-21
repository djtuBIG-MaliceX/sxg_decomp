// _isintTOS @ 0x14081 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall isintTOS@<eax>(long double a1@<st0>)
{
  if ( rint(a1) != a1 )
    return notanint();
  if ( rint(a1 * dbl_56D52) == a1 * dbl_56D52 )
    return evenint();
  return isintTOSret();
}

