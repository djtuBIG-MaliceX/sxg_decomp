// sub_15D1F @ 0x15d1f size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_15D1F(_BYTE *a1, int a2, char a3)
{
  int i; // edi
  __int16 v5; // bx

  for ( i = a2; i != 0; --i )
  {
    LOBYTE(v5) = 0;
    HIBYTE(v5) = *a1;
    *a1 = (unsigned __int16)((unsigned __int8)*a1 | v5) >> a3;
    ++a1;
  }
}

