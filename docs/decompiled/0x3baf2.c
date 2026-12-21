// sub_3BAF2 @ 0x3baf2 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void *__stdcall sub_3BAF2(int a1)
{
  void *result; // eax

  result = sub_3BA44;
  if ( *(_BYTE *)(a1 + 313) != 51 )
    result = sub_34EBC;
  *(_DWORD *)(a1 + 284) = result;
  return result;
}

