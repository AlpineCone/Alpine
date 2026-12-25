package alpine;

import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.os.Bundle;
import org.libsdl.app.SDLActivity;

/** The app around a game. SDL does everything, once it knows which library has the game. */
public class GameActivity extends SDLActivity {
    @Override
    protected String[] getLibraries() {
        try {
            Bundle settings = getPackageManager().getActivityInfo(getComponentName(), PackageManager.GET_META_DATA).metaData;
            return new String[] {settings.getString("alpine.library")};
        } catch (PackageManager.NameNotFoundException problem) {
            throw new IllegalStateException(problem);
        }
    }

    /** Tempra makes this one out of the `main` of the game. */
    @Override
    protected String getMainFunction() {
        return "main";
    }

    /** Tests give arguments to the game. Other apps cannot do that with a finished one. */
    @Override
    protected String[] getArguments() {
        boolean isDebugged = (getApplicationInfo().flags & ApplicationInfo.FLAG_DEBUGGABLE) != 0;
        String[] arguments = isDebugged ? getIntent().getStringArrayExtra("arguments") : null;
        return arguments == null ? new String[0] : arguments;
    }
}
