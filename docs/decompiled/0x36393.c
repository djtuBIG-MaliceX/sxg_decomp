// sub_36393 @ 0x36393 size 0x42
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_36393@<eax>(__int16 a1@<ax>, unsigned __int8 a2)
{
  if ( a1 < 0 )
    return -((-75 * (__int16)(a1 + (unsigned __int8)((unsigned __int16)-(__int16)(a1 * a2) >> 8))) >> 1);
  if ( a1 != 0 )
    ++a1;
  return (75 * (a1 - (unsigned __int8)((unsigned __int16)(a1 * a2) >> 8))) >> 1;
}

