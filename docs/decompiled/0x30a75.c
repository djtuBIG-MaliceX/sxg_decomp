// sub_30A75 @ 0x30a75 size 0x45
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_30A75(int a1)
{
  char *result; // eax
  int i; // esi

  result = (char *)&unk_CF261;
  for ( i = 64; i != 0; --i )
  {
    if ( result[2] == (_BYTE)a1 && *result == BYTE2(a1) && result[1] == BYTE1(a1) )
    {
      *(_DWORD *)(result + 231) = &byte_E8BA0;
      *(_DWORD *)(result + 235) = &byte_E8BA2;
    }
    result += 288;
  }
  return result;
}

