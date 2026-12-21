// sub_3B168 @ 0x3b168 size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void (__stdcall *__stdcall sub_3B168(void (__stdcall **a1)(int a1)))(int a1)
{
  void (__stdcall **v1)(int); // esi
  int i; // edi
  void (__stdcall *result)(int); // eax

  v1 = a1;
  for ( i = 64; i != 0; --i )
  {
    result = *v1;
    if ( *v1 != nullptr && result != nullsub_6 )
      result = (void (__stdcall *)(int))((int (__stdcall *)(_DWORD))result)(a1);
    ++v1;
  }
  return result;
}

