# NAV_Exec_BehaviorTree

<!-- registry:begin (Physical AI Model Taxonomy & Registry v2.1, 13.5) -->
| Registry field | Value |
| --- | --- |
| Primary function | `execution (not a classified function)` |
| Learning paradigm (method) | non_learning |
| Role | non-learning baseline (counted apart from the models, decision 41) |
| weights_origin | not_applicable (non-learning) |
| evidence_level | not_applicable |
| S verdict | **pass**, seed repeats 4/4 pass (see table below) |
| Training / inference / checkpoint / functional validation | S check only / not_tested / not published / not_tested |
<!-- registry:end -->

Part of the *Physical AI* model library of **Statera-Workshop** (PAI-SG Phase 5).

| | |
| --- | --- |
| Check level | **S - first-pass check**: the model runs and converges on a small benchmark under a short fixed budget. Not a performance claim; the detailed verification follows later. |
| What was run | non-learning algorithm |
| Data | random behaviour trees |
| Verdict | **pass** - every tree runs as documented |
| Metric | trees with identical ticks = **1.0** (reference: chance / trivial baseline = 0.204) |
| Compute | CPU, seed 777 |
| Seed repeats (778-781) | 4/4 pass |


## Notes

BehaviorTree.CPP v3 (Faconti), ROS 2 Humble package behaviortree_cpp_v3; 500 trees, 5198 leaves, 1379 ticks, 0 trees differ; tick results and ticks per leaf compared; 2 s CPU; seed 777

## Method and Workshop deviations

See the docstring at the top of `code/ros_base.py`: it names the paper, what is implemented, and every simplification.

## Run

```bash
# 1. data (see code/prep_*.py where present), 2. the check:
python code/ros_base.py --model behaviortree
python - <<'EOF'
import json; print(json.load(open("runs/rosb_behaviortree/result.json")))
EOF
```

`code/common.py` holds the shared logger, the S pass rule and the reference metrics.

## Licence

Code of this repository: MIT (see LICENSE). Pretrained weights, datasets and third-party code that the scripts
download keep their own licences; check them before redistribution or commercial use.
