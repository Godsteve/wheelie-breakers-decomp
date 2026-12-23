void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *msg, ...);
void *operator_new(u32 size, s32 fill);
extern const char lbl_80268310[];
extern const char lbl_80268338[];

typedef struct ResFile {
    void *data;
} ResFile;

void Init__Q34nw4r3g3d7ResFileFv(ResFile *file);
void Bind__Q34nw4r3g3d7ResFileFQ34nw4r3g3d7ResFile(ResFile *file, ResFile other);

typedef struct G3dResourceEx {
    ResFile *file;
} G3dResourceEx;

/* Makes a resource object for a loaded graphics file and prepares the file for use. The data must lie at an
 * address that is a multiple of 32. */
G3dResourceEx *G3dResource_ctor(G3dResourceEx *self, void *data) {
    ResFile *file = operator_new(sizeof(ResFile), 0);

    if (file != NULL) {
        file->data = data;
        /* Stop with an error message when the address is wrong. */
        if ((u32)data & 0x1F) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80268338, 0x3C, lbl_80268310);
        }
    }
    self->file = file;
    if (file != NULL) {
        /* Prepare the file and connect the models in it with its textures. */
        Init__Q34nw4r3g3d7ResFileFv(file);
        file = self->file;
        Bind__Q34nw4r3g3d7ResFileFQ34nw4r3g3d7ResFile(file, *file);
    }
    return self;
}
