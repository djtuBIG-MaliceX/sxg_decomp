// sub_30BBF @ 0x30bbf size 0x17
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30BBF(int a1)
{
  int result; // eax

  for ( result = dword_E8B24; result != 0 && result != a1; result = *(_DWORD *)(result + 36) )
    ;
  return result;
}

