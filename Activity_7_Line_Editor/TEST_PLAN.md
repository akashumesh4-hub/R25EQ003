# Test Plan

| Test | Action | Expected result |
|---|---|---|
| 1 | Display an empty document | Empty-document message |
| 2 | Insert at line 1 | New line becomes line 1 |
| 3 | Insert at end | New line is appended |
| 4 | Insert in middle | Existing lines shift down |
| 5 | Delete valid line | Selected line removed; later lines shift up |
| 6 | Delete from empty document | Safe message |
| 7 | Enter invalid line number | Error message, no crash |
| 8 | Save and restart | Saved lines load |
| 9 | Search existing phrase | Matching line numbers shown |
| 10 | Replace text | First matching occurrence replaced |
| 11 | Show statistics | Line, word and character counts shown |
