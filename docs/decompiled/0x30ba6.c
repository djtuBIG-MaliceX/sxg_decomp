// sub_30BA6 @ 0x30ba6 size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__stdcall sub_30BA6(int a1)
{
  _DWORD *result; // eax

  for ( result = (_DWORD *)dword_E8B24; result != nullptr && *result != a1; result = (_DWORD *)result[9] )
    ;
  return result;
}

