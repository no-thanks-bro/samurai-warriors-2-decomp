# Playbook history

Moved out of `docs/playbook.md` at the handoff after batch 231 (2026-12-17) so that a new
chat has less to read. Reference only; the rules that came out of it are in the playbook.

## Cost and shape of every sitting up to batch 224 (from section 3)

- Size and cost (batches 60–76): a batch takes an Opus agent 23–60 minutes and
  250k–625k tokens — a promotion plus a few functions is the cheap end, a from-scratch
  unit or 8 large functions the dear end. One checkpoint interval (4 batches) is
  1.5M–2.1M tokens and brought +0.7–1.0% each time.
  Batches 77–88: 340k–600k tokens per batch (one from-scratch unit with a wrong file-map
  boundary: 810k, 72 minutes); the three intervals cost 1.8M / 1.9M / 2.3M tokens and
  brought +0.88% / +1.47% / +1.19%. Twelve batches (three intervals) fit in a bit more
  than one 5-hour usage window: the limit hit during the third interval.
  Batches 89–92 (one interval, 2026-12-04/05): +0.556% in the build (22.338% → 22.894%)
  plus ItemModel complete in staging (+0.47% when promoted). The 5-hour limit hit during
  the second pair, so with the main session on Fable **one interval of 4 batches is about
  one usage window**; the user now asks for one interval per sitting.
  Batches 93–96 (one interval, 2026-12-06): +1.136% (22.894% → 24.030%, +38 functions,
  three units promoted) for about 1.16M agent tokens (304k / 306k / 328k / 221k) and
  43–62 minutes per batch — the cheapest interval per percent so far. It fitted in one
  sitting with room left, PC crash included.
  Batches 97–104 (two intervals in one sitting, 2026-12-06): +0.799% and +0.814%
  (24.030% → 25.643%, +61 functions, 69 → 71 units, 43 more functions waiting in
  staging) for about 0.86M and 0.91M agent tokens (115k–307k per batch, 34–52 minutes
  each). Two intervals fitted in one sitting without a cut-off.
  Batches 105–112 (two intervals in one sitting, 2026-12-07): +1.346% and +0.622%
  (25.643% → 27.611%, +149 functions, 29 more waiting in staging) for about 1.06M and
  0.86M agent tokens (189k–355k per batch, 31–55 minutes each). No cut-off.
  Batches 113–116 (a third interval in the same sitting, 2026-12-07): +0.779%
  (27.611% → 28.390%, +71 functions, 17 more waiting in staging) for about 0.83M agent
  tokens (159k–278k per batch, 39–46 minutes each). Three intervals fitted in one chat.
  Batches 117–136 (five intervals in one chat, 2026-12-07 / 08; the user asked for
  "maximum 4 or 5 rounds"): +0.785% / +1.232% / +1.632% / +1.189% / +1.139%
  (28.390% → 34.367%, +470 functions, 70 → 74 units) for about 0.83M / 0.94M / 0.83M /
  0.82M / 0.74M agent tokens (70k–365k per batch, 20–55 minutes each). The 5-hour
  usage limit hit once, after about ten and a half batches; the rest fitted in the
  next window.
  Batches 137–144 (two intervals in one chat, 2026-12-08 / 09): +0.944% and +1.712%
  (34.367% → 37.023%, +226 functions, 74 → 75 units) for about 1.31M and 1.15M agent
  tokens (246k–366k per batch, 19–62 minutes each). No cut-off. The second interval
  ran as one real-build agent beside two harness agents, then one real-build agent
  that merged both staging files.
  Batches 145–152 (two intervals in one chat, 2026-12-09): +0.734% and +1.563%
  (37.023% → 39.320%, +201 functions, 75 → 79 units) for about 1.19M and 0.73M agent
  tokens (129k–365k per batch, 31–60 minutes each). No cut-off. Four from-scratch
  units (146, 148, 150, 151) and four real-build batches; nothing waits in staging.
  Batches 153–164 (two rounds of 6 in one chat, 2026-12-09 — the user asked for "2
  rounds, about 12 batches"): +1.969% and +1.488% (39.320% → 42.777%, +210 functions,
  79 → 90 units) for about 1.3M agent tokens plus batch 156 (not reported — it was
  cut off after its commit) and about 1.4M (138k–351k per batch, 20–45 minutes
  each). The 5-hour limit hit once, a few minutes after the first launch.
  Batches 165–176 (two rounds of 6 in one chat, 2026-12-09 / 10 — the same request
  again): +1.937% and +2.078% (42.777% → 46.792%, +174 functions, 90 → 97 units) for
  about 1.37M and 1.27M agent tokens (107k–355k per batch, 25–60 minutes each; the
  from-scratch batches are the dear ones at 180k–355k, a promotion with five large
  functions cost 242k). The 5-hour limit hit once, during the twelfth batch.
  Batches 177–184 (two intervals in one chat, 2026-12-12 — "2 checkpoint intervals,
  just 8 batches"): +0.755% at the checkpoint after batch 179 and +1.586% after it
  (46.792% → 49.133%, +131 functions, 97 → 106 units, nothing waiting in staging) for
  about 1.8M agent tokens (107k–275k per batch, 30–75 minutes each; the last
  promotion batch took four units for 107k). No usage cut-off; one power loss.
  Batches 185–192 (two rounds in one chat, 2026-12-12 / 13 — "2 checkpoints or
  rounds, something like 8 batches"): +0.685% at the checkpoint after batch 187
  and +1.909% after it (49.133% → 51.727%, +124 functions, 106 → 113 units, nothing
  waiting in staging) for about 1.84M agent tokens (104k–315k per batch, 33–63
  minutes each; a promotion of three small units plus two large functions cost
  104k, a promotion plus nine large functions 315k). No cut-off.
  Batches 193–200 (two rounds in one chat, 2026-12-13 — the same words): +0.536%
  at the first checkpoint (one real-build batch in) and +2.287% after it (51.727%
  → 54.550%, +88 functions, 113 → 118 units, nothing waiting in staging) for about
  2.1M agent tokens (120k–364k per batch, 28–61 minutes each; the study cost 120k
  and gave six functions, the four real-build batches 305k–364k each for the
  promotions plus 6–8 large functions). No usage cut-off; one power loss.
  Batches 201–208 (two rounds in one chat, 2026-12-13 — the same words again):
  +0.570% at the first checkpoint (one real-build batch in) and +1.724% after it
  (54.550% → 56.844%, +54 functions, 118 → 120 units, nothing waiting in staging)
  for about 1.8M agent tokens (104k–338k per batch, 25–86 minutes each; the study
  cost 338k and gave five functions, a merge of four rows plus 18 promoted
  functions 236k). Fewer functions than the sittings before, more bytes each:
  what is left in the open units is large. No cut-off.
  Batches 209–216 (two more rounds in the same chat, 2026-12-13 — "continue for 2
  more checkpoints"): +0.395% at the first checkpoint (one real-build batch in)
  and +2.003% after it (56.844% → 59.242%, +59 functions, 120 → 124 units,
  nothing waiting in staging) for about 1.6M agent tokens (117k–275k per batch,
  23–55 minutes each; a from-scratch batch that matched 27 of 27 cost 117k, the
  study 117k for three functions). One PC crash, no usage cut-off. Sixteen
  batches in one chat worked.
  Batches 217–224 (two rounds in a new chat, 2026-12-15 / 16 — "only do 2
  checkpoints or rounds. In total it should be 8 batches"): +0.530% at the first
  checkpoint (one real-build batch in) and +2.152% after it (59.242% → 61.924%,
  +149 functions, 124 → 127 units, nothing waiting in staging) for about 1.9M
  agent tokens (101k–316k per batch, 24–80 minutes each; the study cost 292k and
  gave four functions, the opener that took untried small functions of old units
  301k for 41 functions, a merge of ten rows plus 31 promoted functions 244k).
  The chat's context was summarised once in the middle; the queue head and
  `STATE.md` "Running / next" carried the sitting across it. No cut-off.
- **A sitting of 12 batches** (153–164) ran as six harness and six real-build batches:
  the harness items finish in half the time, so three of the second round's items
  (159, 160, 162) were written and launched before the first checkpoint; the
  real-build lane then ran 155 → 157 → 161 → 163 → 164 one after the other, two
  promotions each, and nothing waited in staging at the stop. Write the real-build
  promotion items as soon as the harness reports are in (a `--only docs/queue.md`
  commit), so the lane never waits for the checkpoint; the checkpoint itself (own
  verify, `STATE.md`) runs while only harness agents work.
- **The same sitting a second time (165–176), a little tighter**: the three harness
  items of round 2 and then the three promotion items were written into the queue in
  the first minutes (function lists from `tools/funcasm.py --unit`, rows from
  `config/file_map.csv` — a few commands), so every later step of the main session
  was: read the two closing lines, write the "Decision (main session): …" lines the
  report asks for into the promotion item (`--only docs/queue.md` commit), launch
  the next item. A from-scratch item that asks for a boundary report always ends
  `NEEDS FABLE: yes — boundary`, also when nothing changes — that is a small
  decision (playbook §2), not a checkpoint. Launch order that kept three agents busy
  without two real-build agents: 165 + 166 + 168 → 170 (when 166 reported) → 167 +
  172 (when 168 reported) → 174 → 176 → 169 → checkpoint → 171 → 173 → 175. The
  round-1 checkpoint's own verify ran after 169 with no agent running; the ticked
  items stayed in the queue until the handoff because later items pointed at one of
  them ("as item 167 step 1 describes") — write each promotion item complete in
  itself instead.
- **A sitting of 8 batches as four harness and four real-build batches (177–184)**:
  the real-build lane opened with an item that needs no staging file (177: the
  static-callee scan, leads, large functions) beside two from-scratch harness items
  (178, 180); the other two harness items (182, 183 — 183 was written in the first
  minutes from `tools/funcasm.py --unit` lists) started as harness slots came free,
  so all four harness batches had reported before the second real-build batch
  ended. The real-build lane then ran 179 → 181 → 184 alone, each promoting two to
  four staging files (a complete sibling-family unit with no data and no parked file
  costs a promotion a few minutes, so four in one batch is fine when two of them
  are of that kind). The first checkpoint's own verify ran when 179 had reported —
  six batches in, because the build directory is the real-build agent's while it
  runs; the report to the user went out then. While the last two real-build batches
  ran alone, the main session wrote the next sitting's harness items and the
  playbook's handoff parts, so the stop itself was short.
- **The same shape again (185–192), with an eighth item written in the first
  minutes**: the queue held seven items, so the eighth (192, a from-scratch unit
  from the backlog; its function list from `tools/funcasm.py --unit`, its rows
  from `config/file_map.csv`) and the sitting's launch order were written into the
  queue before the first launch. Launch order: 185 + 186 + 188 → 190 (when 188
  reported) → 192 (when 186 reported) → 187 (when 185 reported) → checkpoint (own
  verify with only a harness agent running) → 189 → 191. Each from-scratch report
  got its "Decision (main session): …" lines under the promotion item at once; the
  last promotion item (191) was rewritten to take 192's two files too, with a
  shorter list of large functions, and "commit after each promotion that builds".
  The next sitting's items were written while 189 ran alone. The main session's
  own edit scripts (queue, `STATE.md`) run with the Windows Python: open files
  with `encoding='utf-8'` and keep the file's line endings (`newline=''`).
- **And again (193–200), with a study as the fourth harness item**: launch order
  193 + 194 + 196 → 198 (when 194 reported) → 200 (when 196 reported) → the own
  verify at once when 193 reported (no real-build agent running, four minutes) →
  195 → the checkpoint's report when the fourth batch (198) reported → 197 → 199.
  Item 199 (the study's fix files, what the earlier items left) was written at
  the first checkpoint; the next sitting's eight items went into the queue while
  195 ran and were corrected with one small commit after each later report, so
  the stop needed only the queue's head, the backlog bullet, `STATE.md` and this
  file (one Python script, written while the last batch ran). An "as budget
  allows" entry that three items in a row did not reach (func_00167AD0) went to
  the top of the next item. Running `tools/funcasm.py` while the own verify runs
  fails for some units (`asm/` is being rewritten) — take the lists before or
  after.
- **And again (201–208)**: launch order 201 + 202 + 204 → 206 (when 204 reported)
  → 208 (when 202 reported) → the first checkpoint's report when four batches
  (all harness) had reported → the own verify when 201 reported (86 minutes in)
  → 203 → 205 → 207. A harness report that widens a merge (202: four rows, not
  three) means rewriting the promotion item at once — step by step, with the
  fallbacks in order (the wide merge, the narrow one, the old rows) — and it
  built at the first try. The next sitting's six promotion / harness items were
  written while 203 ran alone (function lists from `tools/funcasm.py --unit`,
  which worked while the real-build agent was not configuring); the real-build
  opener (209) and the backlog bullet went in with the final script, when the
  last batch's "What remains" was known. Docker Desktop is down after a reboot:
  check it before the first launch, not after an agent fails.
- **And again (209–216)**: launch order 209 + 210 + 212 → 214 (when 212 reported)
  → 216 (when 210 reported) → the own verify and the report when 209 reported →
  211 → 213 → 215. Every from-scratch report changed its promotion item (a row
  that is another unit's tail, three rows that are one file, a merge that needs
  `.sdata` and one `.rodata` range from C) — rewrite the item at once, with the
  fallbacks in order. Hand-overs between real-build items ("item 215 can make
  this change with its promotion") go into the next item as one more step the
  moment the report arrives.
- **And again (217–224)**: launch order 217 + 218 + 220 → 222 (when 220 reported)
  → 224 (when 218 reported) → the own verify and the report when 217 reported →
  219 → 221 → 223. The real-build opener needed no staging file (the untried
  small functions of old units, found by a new tool) and was the best batch of
  the sitting. The next sitting's four harness items were written while 219 ran
  alone (in the scratch directory — the real-build agent owns the tree), the
  promotion items while 221 ran, the opener after the last report, when
  `tools/untried.py` gave the current lists; one Python script then wrote the
  queue, `STATE.md` and this file. A queue step that asks an agent to change
  `docs/agent_brief.md` cannot be done by the agent (the brief's hard rule) —
  the main session makes that edit itself at the checkpoint. The final own
  verify runs in the background while the handoff is written.

## What the user said in each sitting up to 2026-12-15 (from section 8)

- 2026-11-29: the user stopped with "let the running batches finish, do the checkpoint,
  then wrap up; I'll say when to continue" — the checkpoint and the full handoff were
  done after batches 75 / 76 and nothing new was launched. Light-Fable mode (option A)
  stays as it is; the user did not ask for option B.
- 2026-11-30: the user said "continue" (batches 77–88 ran). The 5-hour limit cut off
  batches 87 / 88 once; after the reset the user said "continue from where you left off"
  in the same chat and both agents were resumed. Then: "finish this round, wrap up and
  report, but don't launch the next pair; I'll let you know when to continue" — the
  running batch finished, the checkpoint after batch 88 and the full handoff were done,
  89 / 90 were not started. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-04: the user said "continue" in a new chat (batches 89–92 ran). During the
  round: "do this batch, commit, push and wrap up; don't start the next batch — we only
  do these 4 and don't start the next 4; wrap up so a new chat continues from where we
  left off". The 5-hour limit cut off batches 91 / 92; after the reset (2026-12-05) the
  user said "continue from where you left off" in the same chat, both agents were
  resumed and finished, then the checkpoint after batch 92 and the full handoff were
  done. 93 / 94 were not started. Light-Fable mode (option A) stays; option B was not
  asked for.
- 2026-12-06: the user said "continue" in a new chat (batches 93–96 ran; the PC crashed
  once during 93 / 94, the user said "continue" in the same chat and both agents were
  resumed). During 95 / 96: "let this round finish, but don't start the next round; wrap
  up everything and stop after this batch; commit and push as well; the next batch I
  will start in a new chat". The checkpoint after batch 96 and the full handoff were
  done; 97 / 98 were not started. Light-Fable mode (option A) stays; option B was not
  asked for. One round of 4 batches per sitting is how the user runs it now.
- 2026-12-06, second sitting: the user said "Continue, but I want you to do only 2
  checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And I'll
  continue in the new chat later." Batches 97–104 ran with the checkpoint after batch
  100 in between (report printed, work not paused); after 104 the checkpoint and the
  full handoff were done and 105 / 106 were not started. No cut-off happened. When the
  user names a number of intervals, write it into the queue's head and `STATE.md`
  "Running / next" at the first checkpoint, so a cut-off chat knows where to stop.
  Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-07: the user said the same words in a new chat ("Continue, but I want you to
  do only 2 checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And
  I'll continue in the new chat later."). Batches 105–112 ran with the checkpoint after
  batch 108 in between; after 112 the checkpoint and the full handoff were done and
  113 / 114 were not started. No cut-off happened. Light-Fable mode (option A) stays;
  option B was not asked for. Two intervals per sitting is how the user runs it now.
- 2026-12-07, same chat, after the final report: "Let's continue for one more round" —
  one more interval (batches 113–116), then the checkpoint and the full handoff again;
  117 / 118 were not started. "One more round" = one checkpoint interval of 4 batches.
- 2026-12-07, a new chat (into 2026-12-08): "I want you to continue, but do maximum 4
  or 5 checkpoints or rounds, which with each round being 4 batches … you assume that
  I won't say a stop. So after 4 or 5th batch, if I'm not stopping you, you should
  stop by yourself." Five rounds ran (batches 117–136, a report at each checkpoint,
  work never paused); the usage limit cut two agents off once and the user said
  "it has reset now, please continue from where you left off"; after the checkpoint
  after batch 136 the main session stopped by itself with the full handoff; 137 /
  138 were not started. When the user names a maximum number of rounds, plan for the
  larger number, say so at the start, and stop by yourself after the last one.
  Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-08, a new chat (into 2026-12-09): "Continue, but I want you to do only 2
  checkpoint intervals. Meaning just 8 batches. After that, just wrap up. And I'll
  continue in the new chat later." Batches 137–144 ran with the checkpoint after
  batch 140 in between (report printed, work not paused); after 144 the checkpoint
  and the full handoff were done and 145 / 146 / 148 were not started. No cut-off
  happened. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-09, a new chat : the same words again ("Continue, but I
  want you to do only 2 checkpoint intervals. Meaning just 8 batches. After that,
  just wrap up. And I'll continue in the new chat later."). Batches 145–152 ran with
  the checkpoint after batch 148 in between (report printed, work not paused); after
  152 the checkpoint and the full handoff were done and 153 / 154 / 156 were not
  started. No cut-off happened. Light-Fable mode (option A) stays; option B was not
  asked for.
- 2026-12-09, another new chat: "continue, but only do 2 checkpoints or rounds. In
  total it should be something like 12 batches. After that I want you to stop and
  wrap up. I'll continue in a new chat later." Read as two rounds of 6 batches
  (153–158, 159–164) with a checkpoint and a report after each; the standing interval
  of 4 was not changed. The usage limit cut the first three agents off right after
  the launch; the user said "Try again" and they were resumed. After 164 the
  checkpoint and the full handoff were done and 165 / 166 / 168 were not started.
  Light-Fable mode (option A) stays; option B was not asked for. When the user names
  a batch total that does not fit the 4-batch interval, split it into the number of
  rounds they name and say so at the start.
- 2026-12-09, a third chat (into 2026-12-10): the same words again ("continue, but
  only do 2 checkpoints or rounds. In total it should be something like 12 batches.
  After that I want you to stop and wrap up. I'll continue in a new chat later.").
  Two rounds of 6 ran (165–170, 171–176) with a checkpoint and a report after each.
  The usage limit cut the last agent (batch 175) off; the user said "Try again" and
  it was resumed with `SendMessage`. After 176 the checkpoint and the full handoff
  were done and 177 / 178 / 180 were not started. Light-Fable mode (option A) stays;
  option B was not asked for. Two rounds of 6 per sitting is how the user runs it now.
- 2026-12-12, a new chat: "Continue, but I want you to do only 2 checkpoint
  intervals. Meaning just 8 batches. After that, just wrap up. And I'll continue in
  the new chat later." Batches 177–184 ran (real build 177, 179, 181, 184; harness
  178, 180, 182, 183) with a checkpoint and a report after batch 179 (six batches
  had reported by then) and the final one after 184. A power loss cut three agents
  off; the user said "I lost power. Please continue." and they were resumed. After
  184 the checkpoint and the full handoff were done and 185 / 186 / 188 were not
  started. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-12, a second new chat (into 2026-12-13): "continue, but only do 2
  checkpoints or rounds. In total it should be something like 8 batches. After that
  I want you to stop and wrap up. I'll continue in a new chat later." Batches
  185–192 ran (real build 185, 187, 189, 191; harness 186, 188, 190, 192) with a
  checkpoint and a report after batch 187 (five batches had reported by then) and
  the final one after 191. No cut-off happened. After 192 the checkpoint and the
  full handoff were done and 193 / 194 / 196 were not started. Light-Fable mode
  (option A) stays; option B was not asked for.
- 2026-12-13, a new chat: the same words ("continue, but only do 2 checkpoints or
  rounds. In total it should be something like 8 batches. After that I want you to
  stop and wrap up. I'll continue in a new chat later."). Batches 193–200 ran (real
  build 193, 195, 197, 199; harness 194, 196, 198, 200) with a checkpoint and a
  report when four batches had reported and the final one after 199. A power loss
  cut batch 195 off; the user said "I lost power. Please continue. I'm not sure if
  we were finished or not. If we were finished just tell me if not just continue
  until you finish." and the agent was resumed. After 199 the checkpoint and the
  full handoff were done and 201 / 202 / 204 were not started. Light-Fable mode
  (option A) stays; option B was not asked for.
- 2026-12-13, a second new chat: the same words ("continue, but only do 2
  checkpoints or rounds. In total it should be something like 8 batches. After that
  I want you to stop and wrap up. I'll continue in a new chat later."). Batches
  201–208 ran (real build 201, 203, 205, 207; harness 202, 204, 206, 208) with a
  checkpoint and a report when four batches had reported and the final one after
  207. No cut-off happened. After 207 the checkpoint and the full handoff were
  done and 209 / 210 / 212 were not started. Light-Fable mode (option A) stays;
  option B was not asked for.
- 2026-12-13, the same chat, after the final report of batches 201–208: "continue
  for 2 more checkpoints." — two more rounds of 4 (batches 209–216: real build
  209, 211, 213, 215; harness 210, 212, 214, 216) with a checkpoint and a report
  when four batches had reported and the final one after 215. The PC crashed
  once ("My pc crashed. Please continue." — the three agents were resumed). After
  215 the checkpoint and the full handoff were done and 217 / 218 / 220 were not
  started. "N more checkpoints" = N more rounds of 4 batches, then stop by
  yourself again. Light-Fable mode (option A) stays; option B was not asked for.
- 2026-12-15, a new chat: "continue, but only do 2 checkpoints or rounds. In total
  it should be 8 batches. After that I want you to stop and wrap up. I'll continue
  in a new chat later." Batches 217–224 ran (real build 217, 219, 221, 223;
  harness 218, 220, 222, 224) with a checkpoint and a report when five batches
  had reported (217 was the fifth) and the final one after 223 (2026-12-16). No
  cut-off happened. After 223 the checkpoint and the full handoff were done and
  225 / 226 / 228 were not started. Light-Fable mode (option A) stays; option B
  was not asked for.
- 2026-12-17, a new chat: "Continue, but I want you to do only 2 checkpoint intervals.
  Meaning just 8 batches. After that, just wrap up. And I'll continue in the new chat
  later." Batches 225–232 ran; the 5-hour limit cut batch 231 off once after its third
  commit, the user said "continue", the agent was resumed and closed the batch. Then the
  checkpoint and the full handoff; 233 / 234 / 236 were not started. Light-Fable mode
  (option A) stays; option B was not asked for.
- 2026-12-17, the next chat, the same request again: batches 233–240 (real build 233, 235,
  237, 239; harness 234, 236, 238, 240). 63.796% → 66.316% (+2.520%,
  3816 → 3978 functions, 138 → 156 units); agent tokens: about 2.0M
  (111k–336k per batch, 35–95 minutes each). No cut-off happened.
- 2026-12-17 / 18, a new chat, "continue" with no number; after two harness reports the
  user asked to finish the round and wrap up: batches 241 (real build) and 242, 244, 246,
  248 (harness). 66.316% → 66.659% (+0.343%, 3978 → 3982 functions, 156 units; 122
  functions more wait in fourteen staging files); agent tokens: about 1.1M (135k–309k per
  batch, 35–98 minutes each). No cut-off happened.
- 2026-12-18, the same chat, the 8-batch request: batches 243, 245, 247, 249 (real build)
  and 250, 252, 254, 256 (harness). 66.659% → 68.848% (+2.189%, 3982 → 4214 functions,
  156 → 171 units; 61 functions more wait in seven staging files); agent tokens: about
  1.95M (166k–368k per batch, the real-build batches about 90 minutes each). One power
  cut during batch 249, resumed in the same chat.
- 2026-12-18 / 19, a new chat, "continue" with no number; the user stopped it after the
  second real-build batch ("let this checkpoint/round get finished and wrap up"): batches
  251, 253 (real build) and 258, 260, 262, 264, 266, 268, 270, 272, 274, 276 (harness).
  68.848% → 70.176% (4214 → 4331 functions, 171 → 186 units; 272 functions more
  wait in 46 staging files); agent tokens: about 3.2M (190k–310k per batch; a harness
  batch 30–50 minutes, the two real-build batches about two and a half and two hours).
  One usage cut-off (batch 270), resumed in the same chat.
- 2026-12-19, a new chat: first the faster full check (the user asked why the checkpoints
  took longer and left the change to the main session), then one round on the user's
  word, to see how it does: batches 255, 259 (real build) and 278, 280 (harness).
  70.176% → 71.424% (+1.248%, 4331 → 4437 functions, 186 → 205 units; 187 functions more
  wait in 31 staging files); agent tokens: about 1.3M (290k–360k per batch; the harness
  batches about 40 minutes each, the real-build batches 84 and 100 minutes for 7 and 12
  promotions — 6.5–7 minutes per promotion against 12 in the sitting before). No cut-off
  happened.
- 2026-12-19 / 20, the same chat: the process review and its tooling (batches 271, 273,
  277, 275, 286; no decomp), then one round on the user's word as the test of the
  changes: items 261, 263, 279 (real build) and 288, 282 (harness), twelve sessions of
  the `decomp-worker` type. 71.424% → 73.229% (+1.805%, 4437 → 4513 functions, 205 → 224
  units; 12 staging files and the new tu_001B2E80 wait). Measured with
  `tools/agent_cost.py`: about 18M token equivalents (the round before: 23M), sessions of
  37–132 turns with a mean context of 62–161k tokens (before: 155–227 turns, 217k and
  more); about 1 h 45 of agent time (before: 3 h). No cut-off; the chat stood still once
  until the user wrote "continue please".
- 2026-12-20, the same chat, "continue, one more round then stop and report": items 265,
  267 (real build) and 284, 290 (harness studies), eight sessions. 73.229% → 74.409%
  (+1.180%, 4513 → 4636 functions, 224 → 232 units; six staging files and two complete
  rows wait). About 11M token equivalents, sessions of 47–111 turns with a mean context
  of 85–139k tokens, about 1 h 10 of agent time. No cut-off.
- 2026-12-20, the same chat, "continue for 1 more round and then stop": items 269, 281,
  285 (real build) and 292, 294 (harness studies), fifteen sessions. 74.409% → 76.115%
  (+1.706%, 4636 → 4682 functions, 232 → 238 units; nothing waits in `staging/` any
  more). About 15.6M token equivalents, sessions of 33–90 turns with a mean context of
  66–154k tokens, about 2 h of agent time. One power cut in the middle of study 294 Part
  D; the session was resumed in the same chat and nothing was lost.
- 2026-12-20, the same chat, "continue for 1 more round and then stop" (the second time):
  items 283 (tools), 257 (real build) and 296, 298 (harness studies), sixteen sessions.
  76.115% → 77.218% (+1.103%, 4682 → 4696 functions, 238 units; all fourteen are new
  matches). About 25.4M token equivalents, sessions of 41–125 turns with a mean context
  of 64–170k tokens, about 2 h 20 of agent time. No cut-off.
- 2026-12-20/21, the same chat, "continue for 1 more round and then stop" (the third
  time): items 287, 289, 291 (real build) and 300, 302 (harness studies), twenty
  sessions. 77.218% → 78.689% (+1.471%, 4696 → 4707 functions, 238 units; seven fresh
  large functions and four parked ones). About 25.6M token equivalents, sessions of
  26–115 turns with a mean context of 51–208k tokens, about 2 h 30 of agent time. No
  cut-off.
