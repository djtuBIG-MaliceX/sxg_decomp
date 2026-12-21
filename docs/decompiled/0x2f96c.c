// sub_2F96C @ 0x2f96c size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __fastcall sub_2F96C(_DWORD *a1, int a2)
{
  int v2; // eax
  int v3; // esi

  if ( a2 != 0 )
  {
    v2 = 0;
    v3 = 0;
    do
    {
      v2 += *a1;
      v3 += a1[2];
      a1 += 4;
      --a2;
    }
    while ( a2 != 0 );
    dword_E8C84 = v2;
    dword_E8C88 = (int)sub_27EF4((void *)(4 * v2));
    dword_E8C8C = v3;
    dword_E8C90 = (int)sub_27EF4((void *)(4 * v3));
  }
}

