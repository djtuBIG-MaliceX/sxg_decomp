// sub_3B96F @ 0x3b96f size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void *__stdcall sub_3B96F(int a1)
{
  void *result; // eax

  result = nullsub_6;
  if ( *(_BYTE *)(a1 + 313) != 48 )
    result = sub_34EBC;
  *(_DWORD *)(a1 + 284) = result;
  return result;
}

