const path = require("node:path");
const os = require("node:os");
const { createRequire } = require("node:module");

// Từ thư mục config, đi lên một cấp để lấy đường dẫn gốc của dự án Smawa.
const repoRoot = path.resolve(__dirname, "..");
// Tìm thư mục .node-red của người đang chạy Node-RED.
const userDir = path.join(os.homedir(), ".node-red");

// Tìm các thư viện đã cài trong .node-red, bao gồm bcryptjs dùng cho NC9.
const requireFromUserDir = createRequire(
    path.join(userDir, "package.json")
);

module.exports = {
    userDir,

    // Mở đúng tệp flows.json chứa Flow 7 của nhóm.
    flowFile: path.join(repoRoot, "flows.json"),

    // Lưu bảng phiên nc9Sessions và cờ nc9Busy trong RAM. Khởi động lại Node-RED sẽ xóa các giá trị này.
    contextStorage: {
        default: {
            module: "memory"
        }
    },

    // Các node Function truy cập những giá trị bên dưới bằng global.get().
    functionGlobalContext: {
        // Register dùng bcrypt để băm mật khẩu, Login dùng bcrypt để kiểm tra mật khẩu.
        bcrypt: requireFromUserDir("bcryptjs"),

        // Prepare Form lấy đường dẫn này cho Read Users và Write Users. path.join chỉ ghép đường dẫn.
        nc9UsersFile: path.join(
            repoRoot, "data", "user.json"
        )
    }
};