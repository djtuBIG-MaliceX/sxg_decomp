// sub_14F37 @ 0x14f37 size 0x13a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_14F37@<eax>(_DWORD *a1@<eax>, int a2@<ecx>, PCSZ a3, const void *a4)
{
  void *v6; // edi
  const void *v7; // esi
  _DWORD *v8; // eax

  if ( a2 < 0 )
    return 0;
  if ( a2 <= 1 )
  {
    if ( sub_14EDF(a3, L"easyset") != 0 )
    {
      v8 = &unk_56EEC;
    }
    else if ( sub_14EDF(a3, L"fs") != 0 )
    {
      v8 = &unk_56EF0;
    }
    else if ( sub_14EDF(a3, L"reverb") != 0 )
    {
      v8 = &unk_56EF4;
    }
    else if ( sub_14EDF(a3, L"chorus") != 0 )
    {
      v8 = &unk_56EF8;
    }
    else if ( sub_14EDF(a3, L"variation") != 0 )
    {
      v8 = &unk_56EFC;
    }
    else if ( sub_14EDF(a3, L"cpuload") != 0 )
    {
      v8 = &unk_56F00;
    }
    else if ( sub_14EDF(a3, L"poly") != 0 )
    {
      v8 = &unk_56F04;
    }
    else if ( sub_14EDF(a3, L"taskbar") != 0 )
    {
      v8 = &unk_56F08;
    }
    else
    {
      if ( sub_14EDF(a3, L"waveset") == 0 )
        return 0;
      v8 = &unk_56F0C;
    }
    sub_14F23(v8, a1, a2);
    return 1;
  }
  if ( a2 == 2 )
  {
    v7 = a4;
    v6 = &unk_56EEC;
    goto LABEL_6;
  }
  if ( a2 == 3 )
  {
    v6 = (void *)a4;
    v7 = &unk_56EEC;
LABEL_6:
    qmemcpy(v6, v7, 36);
    return 1;
  }
  return 0;
}

