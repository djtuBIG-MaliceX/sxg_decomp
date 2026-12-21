// sub_3820F @ 0x3820f size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_WORD *__userpurge sub_3820F@<eax>(_WORD *result@<eax>, unsigned __int8 *a2@<edx>, int a3@<ecx>, unsigned __int16 a4)
{
  _WORD *v4; // esi
  int i; // edi
  _BYTE *v6; // edx

  v4 = result;
  if ( a4 != 0 )
  {
    for ( i = a4; i != 0; --i )
    {
      LOWORD(a3) = *a2;
      v6 = a2 + 1;
      LOWORD(result) = *v6 & 0x7F;
      a3 <<= 7;
      result = (_WORD *)((char *)result + a3);
      a2 = v6 + 1;
      *v4++ = (_WORD)result;
    }
  }
  return result;
}

