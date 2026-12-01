package com.oplus.graphics;

import android.graphics.Path;
import android.graphics.RectF;

public class OplusPathAdapter {
    public static final int OLD_PATH_SMOOTH = 0;
    public static final int NEW_PATH_SMOOTH = 1;

    private final Path mPath;
    private final int mSmoothType;

    public OplusPathAdapter(Path path, int smoothType) {
        this.mPath = path;
        this.mSmoothType = smoothType;
    }

    public void addSmoothRoundRect(RectF rect, float rx, float ry, Path.Direction dir) {
        if (mPath != null && rect != null && dir != null) {
            mPath.addRoundRect(rect, rx, ry, dir);
        }
    }

    public void addSmoothRoundRect(RectF rect, float rx, float ry, float smoothness, Path.Direction dir) {
        if (mPath != null && rect != null && dir != null) {
            mPath.addRoundRect(rect, rx, ry, dir);
        }
    }

    public void addSmoothRoundRect(RectF rect, float[] radii, Path.Direction dir) {
        if (mPath != null && rect != null && radii != null && dir != null) {
            mPath.addRoundRect(rect, radii, dir);
        }
    }

    /**
     * COUI (com.coui.appcompat.roundRect.COUIShapePath) uses this overload when it
     * builds squircle panels, e.g. the bottom sheet in OnePlus Gallery. Without it the
     * app dies with NoSuchMethodError on layout.
     */
    public void addSmoothRoundRect(RectF rect, float[] radii, Path.Direction dir, float smoothness) {
        if (mPath != null && rect != null && radii != null && dir != null) {
            mPath.addRoundRect(rect, radii, dir);
        }
    }

    public void addSmoothRoundRect(float left, float top, float right, float bottom, float rx, float ry, Path.Direction dir) {
        if (mPath != null && dir != null) {
            mPath.addRoundRect(left, top, right, bottom, rx, ry, dir);
        }
    }
}
