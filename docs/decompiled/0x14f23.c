// sub_14F23 @ 0x14f23 size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__userpurge sub_14F23@<eax>(_DWORD *result@<eax>, _DWORD *a2@<ecx>, int a3)
{
  if ( a3 != 0 )
  {
    result = (_DWORD *)*result;
    *a2 = result;
  }
  else
  {
    *result = *a2;
  }
  return result;
}

