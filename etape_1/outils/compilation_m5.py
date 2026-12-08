Import("env")

# SimpleWiNo fournit aussi des exemples pour d'autres cartes.
# Le pilote M5Stack utilisé par le TP se trouve dans utility/.
def ignorer_exemple(environnement, source):
    return None


env.AddBuildMiddleware(ignorer_exemple, "*/bsp_examples/*")
