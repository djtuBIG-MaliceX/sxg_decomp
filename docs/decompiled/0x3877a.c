// sub_3877A @ 0x3877a size 0x15
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_3877A@<ax>(unsigned __int16 a1@<ax>)
{
  if ( a1 > 0x7Fu )
    LOBYTE(a1) = 127;
  return word_50008[(unsigned __int8)a1];
}

