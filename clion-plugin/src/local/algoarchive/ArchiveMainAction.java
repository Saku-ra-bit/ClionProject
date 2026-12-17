package local.algoarchive;

import com.intellij.notification.NotificationGroupManager;
import com.intellij.notification.NotificationType;
import com.intellij.openapi.actionSystem.ActionUpdateThread;
import com.intellij.openapi.actionSystem.AnAction;
import com.intellij.openapi.actionSystem.AnActionEvent;
import com.intellij.openapi.command.WriteCommandAction;
import com.intellij.openapi.editor.Document;
import com.intellij.openapi.fileEditor.FileDocumentManager;
import com.intellij.openapi.project.Project;
import com.intellij.openapi.vfs.LocalFileSystem;
import com.intellij.openapi.vfs.VirtualFile;
import org.jetbrains.annotations.NotNull;

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.time.LocalDate;
import java.time.format.DateTimeFormatter;

public class ArchiveMainAction extends AnAction {

    private static final String DEFAULT_TEMPLATE = """
            #include <bits/stdc++.h>
            using namespace std;

            void solve() {
                // 在这里写当前题目的解答
            }

            int main() {
                ios::sync_with_stdio(false);
                cin.tie(nullptr);

            #ifdef LOCAL
                // 需要从 input.txt 读样例时，取消下面这行注释即可
                // freopen(INPUT_FILE, "r", stdin);
            #endif

                solve();
                return 0;
            }
            """;

    @Override
    public @NotNull ActionUpdateThread getActionUpdateThread() {
        return ActionUpdateThread.BGT;
    }

    @Override
    public void update(@NotNull AnActionEvent e) {
        e.getPresentation().setEnabled(e.getProject() != null);
    }

    @Override
    public void actionPerformed(@NotNull AnActionEvent e) {
        Project project = e.getProject();
        if (project == null || project.getBasePath() == null) {
            return;
        }

        try {
            FileDocumentManager docManager = FileDocumentManager.getInstance();
            docManager.saveAllDocuments();

            String basePath = project.getBasePath();
            Path mainPath = Paths.get(basePath, "main.cpp");
            Path templatePath = Paths.get(basePath, "templates", "main.cpp");
            Path archiveDir = Paths.get(basePath, "archive");

            if (!Files.exists(mainPath)) {
                notify(project, "未找到 main.cpp，无法归档。", NotificationType.WARNING);
                return;
            }

            String rawMain = Files.readString(mainPath, StandardCharsets.UTF_8);
            String rawTemplate = Files.exists(templatePath)
                    ? Files.readString(templatePath, StandardCharsets.UTF_8)
                    : DEFAULT_TEMPLATE;

            String normalizedMain = rawMain.replace("\r\n", "\n").trim();
            String normalizedTemplate = rawTemplate.replace("\r\n", "\n").trim();

            if (normalizedMain.isEmpty() || normalizedMain.equals(normalizedTemplate)) {
                notify(project, "main.cpp 仍是初始模板，已跳过归档。", NotificationType.INFORMATION);
                return;
            }

            Files.createDirectories(archiveDir);
            String dateStr = LocalDate.now().format(DateTimeFormatter.ISO_LOCAL_DATE);
            int idx = 1;
            Path targetPath;
            String fileName;
            do {
                fileName = String.format("%s_%02d.cpp", dateStr, idx);
                targetPath = archiveDir.resolve(fileName);
                idx++;
            } while (Files.exists(targetPath));

            Files.writeString(targetPath, rawMain, StandardCharsets.UTF_8);
            LocalFileSystem.getInstance().refreshAndFindFileByNioFile(targetPath);

            String resetText = rawTemplate.replace("\r\n", "\n");
            VirtualFile mainVf = LocalFileSystem.getInstance().refreshAndFindFileByNioFile(mainPath);
            Document doc = mainVf != null ? docManager.getDocument(mainVf) : null;

            if (doc != null) {
                WriteCommandAction.runWriteCommandAction(
                        project,
                        "Archive and Reset main.cpp",
                        null,
                        () -> doc.setText(resetText)
                );
                docManager.saveDocument(doc);
            } else {
                Files.writeString(mainPath, resetText, StandardCharsets.UTF_8);
                if (mainVf != null) {
                    mainVf.refresh(false, false);
                }
            }

            notify(project, "已归档到 archive/" + fileName + " 并重置 main.cpp", NotificationType.INFORMATION);
        } catch (Exception ex) {
            notify(project, "归档失败：" + ex.getMessage(), NotificationType.ERROR);
        }
    }

    private static void notify(Project project, String content, NotificationType type) {
        NotificationGroupManager.getInstance()
                .getNotificationGroup("AlgoArchive")
                .createNotification("Algo Archive", content, type)
                .notify(project);
    }
}
