// sub_394E7 @ 0x394e7 size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__stdcall sub_394E7(int a1, _DWORD *a2)
{
  _DWORD *v2; // edx
  _DWORD *result; // eax
  _DWORD *v4; // edi

  v2 = (_DWORD *)(a1 + 224);
  result = *(_DWORD **)(a1 + 224);
  v4 = nullptr;
  if ( result != nullptr )
  {
    while ( result != a2 )
    {
      v2 = result + 10;
      v4 = result;
      result = (_DWORD *)result[10];
      if ( result == nullptr )
        return result;
    }
    *v2 = a2[10];
    a2[10] = 0;
    result = (_DWORD *)(a1 + 228);
    if ( a2 == *(_DWORD **)(a1 + 228) )
      *result = v4;
  }
  return result;
}

