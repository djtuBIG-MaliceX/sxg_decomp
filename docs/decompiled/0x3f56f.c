// sub_3F56F @ 0x3f56f size 0x83
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_3F56F(_BYTE *a1, unsigned __int16 a2, int a3)
{
  int v3; // ecx
  char *result; // eax
  __int16 i; // cx

  if ( *a1 == 0xFF )
  {
    v3 = *(_DWORD *)(*(_DWORD *)(a3 + 232) + 92);
    result = *(char **)v3;
    for ( i = *(_WORD *)(v3 + 4); i != 0; --i )
    {
      if ( (unsigned __int8)result[14] <= a2 && a2 <= (unsigned __int8)result[15] )
        return result;
      result = *((char **)result + 5);
    }
    return &byte_E8B40;
  }
  else
  {
    for ( result = (char *)(dword_F34CC + 16 * (*(unsigned __int16 *)(dword_F34C8 + 2 * (unsigned __int8)*a1) >> 4));
          (unsigned __int8)(result[15] & 0x7F) < a2 && result[15] >= 0;
          result += 16 )
    {
      ;
    }
  }
  return result;
}

