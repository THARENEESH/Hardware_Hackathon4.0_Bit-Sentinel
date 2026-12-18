"""
Drill Bit Wear & Breakage Detection - Full ML Pipeline
1. Data Cleaning (duplicates, invalid labels)
2. Stratified Train/Test Split (prevents data leakage)
3. Train-only Outlier Clipping + SimpleImputer (no StandardScaler so Python == ESP32 C)
4. 5-Fold CV, Balanced Accuracy, ROC-AUC, Classification Report & Confusion Matrix
5. Export to drill_model.pkl, trained_model/ (pkl, report, plot, metadata.json) & esp32_inference/drill_model.h
"""

import json
import os
import pickle
import joblib
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
import sklearn
from sklearn.ensemble import RandomForestClassifier
from sklearn.impute import SimpleImputer
from sklearn.metrics import (
    accuracy_score,
    balanced_accuracy_score,
    classification_report,
    confusion_matrix,
    roc_auc_score,
)
from sklearn.model_selection import StratifiedKFold, cross_val_score, train_test_split
from sklearn.pipeline import Pipeline

FEATURE_COLS = [
    "acs_output_mv",
    "current_change_a",
    "gpio_voltage_mv",
    "rpm",
    "vibration_rms",
    "temperature",
]
CLASS_NAMES = ["Normal", "Moderate_Blunt", "Warning_Broken"]


def export_rf_to_c(clf: RandomForestClassifier, out_path: str, func_name: str = "drill_model_predict"):
    n_classes = clf.n_classes_
    lines = ["#ifndef DRILL_MODEL_H", "#define DRILL_MODEL_H", "#include <stdint.h>", ""]
    for idx, estimator in enumerate(clf.estimators_):
        tree = estimator.tree_
        lines.append(f"static inline int {func_name}_tree_{idx}(const float *f) {{")

        def recurse(node: int, depth: int):
            indent = "  " * depth
            if tree.feature[node] != -2:
                feat = tree.feature[node]
                thresh = tree.threshold[node]
                lines.append(f"{indent}if (f[{feat}] <= {thresh:.6f}f) {{")
                recurse(tree.children_left[node], depth + 1)
                lines.append(f"{indent}}} else {{")
                recurse(tree.children_right[node], depth + 1)
                lines.append(f"{indent}}}")
            else:
                cls = int(np.argmax(tree.value[node][0]))
                lines.append(f"{indent}return {cls};")

        recurse(0, 1)
        lines.append("}\n")

    lines.append(f"static inline int32_t {func_name}(const float *features, int n_features) {{")
    lines.append("  (void)n_features;")
    lines.append(f"  int votes[{n_classes}] = {{0}};")
    for idx in range(len(clf.estimators_)):
        lines.append(f"  votes[{func_name}_tree_{idx}(features)]++;")
    lines.append("  int best_cls = 0;")
    lines.append(f"  for (int i = 1; i < {n_classes}; i++) {{")
    lines.append("    if (votes[i] > votes[best_cls]) best_cls = i;")
    lines.append("  }")
    lines.append("  return best_cls;\n}\n#endif // DRILL_MODEL_H")

    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def main():
    df = pd.read_csv("drillguard_v2_1500.csv")
    df = df.drop_duplicates().dropna(subset=["ml_label"]).copy()

    print("\nClass Distribution:")
    print(df["ml_label"].value_counts())

    X = df[FEATURE_COLS].values
    y = df["ml_label"].astype(int).values

    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.2, random_state=42, stratify=y
    )

    # Clip outliers using training set bounds only (prevents data leakage)
    q_low = np.quantile(X_train, 0.005, axis=0)
    q_high = np.quantile(X_train, 0.995, axis=0)
    X_train = np.clip(X_train, q_low, q_high)
    X_test = np.clip(X_test, q_low, q_high)

    # No StandardScaler so Python pipeline and ESP32-S3 C trees match identically
    pipeline = Pipeline([
        ("imputer", SimpleImputer(strategy="median")),
        ("rf", RandomForestClassifier(
            n_estimators=100,
            max_depth=6,
            min_samples_split=10,
            min_samples_leaf=5,
            class_weight="balanced",
            random_state=42,
        )),
    ])

    cv = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)
    cv_scores = cross_val_score(pipeline, X_train, y_train, cv=cv, scoring="f1_macro")
    print(f"\n5-Fold CV Macro-F1: {cv_scores.mean():.4f} (+/- {cv_scores.std():.4f})")

    pipeline.fit(X_train, y_train)
    train_acc = accuracy_score(y_train, pipeline.predict(X_train))
    y_pred = pipeline.predict(X_test)
    y_prob = pipeline.predict_proba(X_test)

    acc = accuracy_score(y_test, y_pred)
    bal_acc = balanced_accuracy_score(y_test, y_pred)
    roc_auc = roc_auc_score(y_test, y_prob, multi_class="ovr", average="macro")

    print("\n========== MODEL TEST RESULTS ==========")
    print("Training samples:", len(X_train))
    print("Testing samples:", len(X_test))
    print("Train Accuracy:", round(train_acc * 100, 2), "%")
    print("Test Accuracy:", round(acc * 100, 2), "%")
    print("Balanced Accuracy:", round(bal_acc * 100, 2), "%")
    print("ROC-AUC:", round(roc_auc, 4))
    print("\nPredicted Class Distribution:")
    print(pd.Series(y_pred).value_counts().sort_index())
    print("\nActual Class Distribution:")
    print(pd.Series(y_test).value_counts().sort_index())
    print("\nClassification Report:")
    print(classification_report(y_test, y_pred, labels=[0, 1, 2], target_names=CLASS_NAMES, zero_division=0))
    print("Confusion Matrix:")
    print(confusion_matrix(y_test, y_pred))

    with open("drill_model.pkl", "wb") as f:
        pickle.dump(pipeline, f)

    rf_model = pipeline.named_steps["rf"]
    os.makedirs("esp32_inference", exist_ok=True)
    export_rf_to_c(rf_model, os.path.join("esp32_inference", "drill_model.h"))

    os.makedirs("trained_model", exist_ok=True)
    joblib.dump(rf_model, "trained_model/random_forest_model.pkl")

    with open("trained_model/training_report.txt", "w", encoding="utf-8") as f:
        f.write(f"Accuracy: {acc * 100:.2f}%\nBalanced Accuracy: {bal_acc * 100:.2f}%\nROC-AUC: {roc_auc:.4f}\n\n")
        f.write(classification_report(y_test, y_pred, target_names=CLASS_NAMES))

    with open("trained_model/model_metadata.json", "w", encoding="utf-8") as f:
        json.dump({
            "model_name": "Random Forest",
            "number_of_trees": len(rf_model.estimators_),
            "features": FEATURE_COLS,
            "classes": CLASS_NAMES,
            "accuracy": float(acc),
            "balanced_accuracy": float(bal_acc),
            "roc_auc": float(roc_auc),
            "sklearn_version": sklearn.__version__,
        }, f, indent=4)

    plt.figure(figsize=(10, 5))
    plt.bar(FEATURE_COLS, rf_model.feature_importances_)
    plt.xlabel("Features")
    plt.ylabel("Importance")
    plt.title("Random Forest Feature Importance")
    plt.xticks(rotation=30, ha="right")
    plt.tight_layout()
    plt.savefig("trained_model/feature_importance.png")
    plt.close()

    print("Model training completed!")


if __name__ == "__main__":
    main()
