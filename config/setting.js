const path = require("node:path");
const os = require("node:os");
const { createRequire } = require("node:module");

const repoRoot = path.resolve(__dirname, "..");
const userDir = path.join(os.homedir(), ".node-red");

const requireFromUserDir = createRequire(
    path.join(userDir, "package.json")
);

module.exports = {
    userDir,

    flowFile: path.join(repoRoot, "flows.json"),

    contextStorage: {
        default: {
            module: "memory"
        }
    },

    functionGlobalContext: {
        bcrypt: requireFromUserDir("bcryptjs"),

        nc9UsersFile: path.join(
            repoRoot, "data", "user.json"
        )
    }
};