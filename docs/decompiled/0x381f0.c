// sub_381F0 @ 0x381f0 size 0x1f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_WORD *__userpurge sub_381F0@<eax>(_WORD *result@<eax>, unsigned __int8 *a2@<ecx>, unsigned __int16 a3)
{
  int i; // edx

  if ( a3 != 0 )
  {
    for ( i = a3; i != 0; --i )
      *result++ = *a2++;
  }
  return result;
}

